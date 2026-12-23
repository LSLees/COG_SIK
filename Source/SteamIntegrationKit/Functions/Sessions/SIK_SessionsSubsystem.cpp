// Copyright (c) 2024 Betide Studio. All Rights Reserved.


#include "SIK_SessionsSubsystem.h"

#include "OnlineSubsystem.h"
#include "OnlineSubsystemSteam.h"
#include "OnlineSubsystemUtils.h"
#include "SIK_SharedFile.h"
#include "Async/Async.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "Interfaces/OnlineSessionInterface.h"
#if !WITH_ENGINE_STEAM
#include "OnlineSubsystemSteam/Private/OnlineSessionInterfaceSteam.h"
#endif
#if WITH_STEAMKIT && !WITH_ENGINE_STEAM
#include <isteammatchmaking.h>
#include <isteamuser.h>
#include <steam_api_common.h>
#endif

void USIK_SessionsSubsystem::Func_OnSessionUserInviteAccepted(bool bWasSuccessful, int ControllerId, TSharedPtr<const FUniqueNetId> UniqueNetId,
	const FOnlineSessionSearchResult& OnlineSessionSearchResult)
{
	FBlueprintSessionResult Result;
	Result.OnlineResult = OnlineSessionSearchResult;
	OnSessionUserInviteAccepted.Broadcast(bWasSuccessful, Result);
}

USIK_SessionsSubsystem::USIK_SessionsSubsystem()
{
	if(	IOnlineSubsystem* OnlineSub = IOnlineSubsystem::Get(STEAM_SUBSYSTEM))
	{
		if (IOnlineSessionPtr SessionPtr = OnlineSub->GetSessionInterface())
		{
			SessionPtr->AddOnSessionUserInviteAcceptedDelegate_Handle(FOnSessionUserInviteAcceptedDelegate::CreateUObject(this, &USIK_SessionsSubsystem::Func_OnSessionUserInviteAccepted));
#if WITH_ENGINE_STEAM && ONLINESUBSYSTEMSTEAM_PACKAGE
			SessionPtr->OnCreateSessionCompleteDelegates.AddUObject(this, &USIK_SessionsSubsystem::TrackCreatedSession);
			SessionPtr->OnJoinSessionCompleteDelegates.AddUObject(this, &USIK_SessionsSubsystem::TrackJoinedSession);
#endif
		}
	}
#if WITH_ENGINE_STEAM && ONLINESUBSYSTEMSTEAM_PACKAGE
	m_CallbackLobbyEnter.Register(this, &USIK_SessionsSubsystem::OnLobbyEnterCallback);
#endif
}

USIK_SessionsSubsystem::~USIK_SessionsSubsystem()
{
#if WITH_ENGINE_STEAM && ONLINESUBSYSTEMSTEAM_PACKAGE
	m_CallbackLobbyEnter.Unregister();
#endif
#if !WITH_ENGINE_STEAM
	if(	IOnlineSubsystem* OnlineSub = IOnlineSubsystem::Get(STEAM_SUBSYSTEM))
	{
		if (FOnlineSubsystemSteam* SteamRef = static_cast<FOnlineSubsystemSteam*>(OnlineSub))
		{
			if(FOnlineSessionSteamPtr SteamSessionPtr = StaticCastSharedPtr<FOnlineSessionSteam>(SteamRef->GetSessionInterface()))
			{
				SteamSessionPtr->ClearOnSessionUserInviteAcceptedDelegate_Handle(OnSessionUserInviteAcceptedDelegateHandle);
			}
		}
	}
#endif
}

#if WITH_ENGINE_STEAM && ONLINESUBSYSTEMSTEAM_PACKAGE
void USIK_SessionsSubsystem::TrackCreatedSession(FName SessionName, bool bWasSuccessful)
{
	if(bWasSuccessful)
	{
		TrackedSessionNames.AddUnique(SessionName);
	}
}

void USIK_SessionsSubsystem::TrackJoinedSession(FName SessionName, EOnJoinSessionCompleteResult::Type Result)
{
	if(Result == EOnJoinSessionCompleteResult::Success)
	{
		TrackedSessionNames.AddUnique(SessionName);
	}
}

void USIK_SessionsSubsystem::OnLobbyEnterCallback(LobbyEnter_t* pParam)
{
	if(pParam->m_EChatRoomEnterResponse != static_cast<uint32>(k_EChatRoomEnterResponseSuccess))
	{
		return;
	}
	const int64 LobbyId = static_cast<int64>(pParam->m_ulSteamIDLobby);
	TWeakObjectPtr<USIK_SessionsSubsystem> WeakThis(this);
	AsyncTask(ENamedThreads::GameThread, [WeakThis, LobbyId]()
	{
		if(USIK_SessionsSubsystem* Self = WeakThis.Get())
		{
			Self->TrackedLobbyIds.AddUnique(LobbyId);
		}
	});
}
#endif

TArray<FSIK_CurrentSessionInfo> USIK_SessionsSubsystem::GetAllJoinedSessionsAndLobbies(UObject* Context)
{
#if !WITH_ENGINE_STEAM
	TArray<FSIK_CurrentSessionInfo> SessionNames;
	
	if(Context)
	{
		if(!Context->GetWorld())
		{
			return SessionNames;
		}
		if(	IOnlineSubsystem* OnlineSub = Online::GetSubsystem(Context->GetWorld(), STEAM_SUBSYSTEM))
		{
			if (FOnlineSubsystemSteam* SteamRef = static_cast<FOnlineSubsystemSteam*>(OnlineSub))
			{
				if(FOnlineSessionSteamPtr SteamSessionPtr = StaticCastSharedPtr<FOnlineSessionSteam>(SteamRef->GetSessionInterface()))
				{
					// First, add all sessions from the Sessions array (SIK-created lobbies)
					for(auto& SessionEntry : SteamSessionPtr->Sessions)
					{
						if(SessionEntry.SessionInfo.IsValid())
						{
							FOnlineSessionInfoSteam* SessionInfo = (FOnlineSessionInfoSteam*)SessionEntry.SessionInfo.Get();
							if(SessionInfo->SessionId->IsValid())
							{
								// Extract the Steam ID from SessionId (FUniqueNetIdSteam contains CSteamID)
								FString SessionIdString = SessionInfo->SessionId->ToString();
								FSIK_SteamId LobbySteamId(SessionIdString);
								SessionNames.Add(FSIK_CurrentSessionInfo(SessionEntry.SessionName.ToString(), LobbySteamId));
							}
						}
					}
					
					// Then, query Steam directly for all lobbies the user is a member of
					// This includes lobbies created via SDK methods (SteamMatchmaking()->CreateLobby)
#if (WITH_ENGINE_STEAM && ONLINESUBSYSTEMSTEAM_PACKAGE) || (WITH_STEAMKIT && !WITH_ENGINE_STEAM)
					if(SteamMatchmaking())
					{
						// Steam allows up to 64 lobbies to be tracked
						// Iterate through indices and check if we're a member
						for(int32 LobbyIdx = 0; LobbyIdx < 64; LobbyIdx++)
						{
							CSteamID LobbyID = SteamMatchmaking()->GetLobbyByIndex(LobbyIdx);
							if(LobbyID.IsValid())
							{
								// Verify we're actually a member by checking if we can access lobby members
								int32 NumMembers = SteamMatchmaking()->GetNumLobbyMembers(LobbyID);
								if(NumMembers > 0)
								{
									// Check if we're actually in this lobby by looking for our Steam ID in members
									CSteamID OurSteamID = SteamUser()->GetSteamID();
									bool bIsMember = false;
									for(int32 MemberIdx = 0; MemberIdx < NumMembers; MemberIdx++)
									{
										CSteamID MemberID = SteamMatchmaking()->GetLobbyMemberByIndex(LobbyID, MemberIdx);
										if(MemberID == OurSteamID)
										{
											bIsMember = true;
											break;
										}
									}
									
									if(bIsMember)
									{
										// Check if this lobby is already in our SessionNames list
										FSIK_SteamId LobbySteamId = FSIK_SteamId(LobbyID);
										bool bAlreadyAdded = false;
										for(const FSIK_CurrentSessionInfo& ExistingSession : SessionNames)
										{
											// Compare lobby IDs to avoid duplicates
											FString ExistingLobbyIdString = FString::Printf(TEXT("%llu"), ExistingSession.LobbyId.Result);
											FString NewLobbyIdString = FString::Printf(TEXT("%llu"), LobbySteamId.Result);
											if(ExistingLobbyIdString == NewLobbyIdString)
											{
												bAlreadyAdded = true;
												break;
											}
										}
										
										// Add if not already in the list
										if(!bAlreadyAdded)
										{
											SessionNames.Add(FSIK_CurrentSessionInfo(TEXT("SDK_Lobby"), LobbySteamId));
										}
									}
								}
							}
							else
							{
								// No more lobbies at this index or beyond
								break;
							}
						}
					}
#endif
					
					return SessionNames;
				}
			}
		}
	}
	return SessionNames;
#elif ONLINESUBSYSTEMSTEAM_PACKAGE
	TArray<FSIK_CurrentSessionInfo> Sessions;
	UWorld* World = Context ? Context->GetWorld() : nullptr;
	if(!World)
	{
		return Sessions;
	}
	const UGameInstance* GameInstance = World->GetGameInstance();
	const USIK_SessionsSubsystem* Tracker = GameInstance ? GameInstance->GetSubsystem<USIK_SessionsSubsystem>() : nullptr;

	// Sessions made through the online subsystem, looked up by name.
	if(IOnlineSubsystem* OnlineSub = Online::GetSubsystem(World, STEAM_SUBSYSTEM))
	{
		if(IOnlineSessionPtr SessionPtr = OnlineSub->GetSessionInterface())
		{
			TArray<FName> Names = { FName(TEXT("GameSession")), FName(TEXT("PartySession")) };
			if(Tracker)
			{
				for(const FName& Name : Tracker->TrackedSessionNames)
				{
					Names.AddUnique(Name);
				}
			}
			for(const FName& Name : Names)
			{
				const FNamedOnlineSession* Session = SessionPtr->GetNamedSession(Name);
				if(Session && Session->SessionInfo.IsValid() && Session->SessionInfo->GetSessionId().IsValid())
				{
					const FString SessionId = Session->SessionInfo->GetSessionId().ToString();
					Sessions.Add(FSIK_CurrentSessionInfo(Name.ToString(), FSIK_SteamId(SessionId)));
				}
			}
		}
	}

	// Lobbies made directly through the Steam SDK nodes, if the user is still a member.
	if(Tracker && SteamMatchmaking() && SteamUser())
	{
		const CSteamID OurSteamID = SteamUser()->GetSteamID();
		for(const int64 TrackedId : Tracker->TrackedLobbyIds)
		{
			const FSIK_SteamId LobbyId(TrackedId);
			if(Sessions.ContainsByPredicate([&LobbyId](const FSIK_CurrentSessionInfo& Info) { return Info.LobbyId.Result == LobbyId.Result; }))
			{
				continue;
			}
			const CSteamID SteamLobbyId = LobbyId.GetSteamID();
			const int32 NumMembers = SteamMatchmaking()->GetNumLobbyMembers(SteamLobbyId);
			for(int32 MemberIdx = 0; MemberIdx < NumMembers; MemberIdx++)
			{
				if(SteamMatchmaking()->GetLobbyMemberByIndex(SteamLobbyId, MemberIdx) == OurSteamID)
				{
					Sessions.Add(FSIK_CurrentSessionInfo(TEXT("SDK_Lobby"), LobbyId));
					break;
				}
			}
		}
	}
	return Sessions;
#else
	return TArray<FSIK_CurrentSessionInfo>();
#endif
}

bool USIK_SessionsSubsystem::IsSIKActive(UObject* Context)
{
	if (const IOnlineSubsystem* OnlineSubsystem = Online::GetSubsystem(Context->GetWorld(), STEAM_SUBSYSTEM))
	{
		return true;
	}
	return false;
}