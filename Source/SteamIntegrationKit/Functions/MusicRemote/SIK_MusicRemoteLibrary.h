// Copyright (c) 2024 Betide Studio. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "SIK_SharedFile.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "SIK_MusicRemoteLibrary.generated.h"

/**
 * 
 */
UCLASS()
class STEAMINTEGRATIONKIT_API USIK_MusicRemoteLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, Category = "Steam Integration Kit || SDK Functions || Music Remote", meta = (DeprecatedFunction, DeprecationMessage = "Valve removed ISteamMusicRemote in Steamworks SDK 1.63. This node does nothing and returns false on newer SDKs."))
	static bool ActivationSuccess(bool bValue);

	UFUNCTION(BlueprintCallable, Category = "Steam Integration Kit || SDK Functions || Music Remote", meta = (DeprecatedFunction, DeprecationMessage = "Valve removed ISteamMusicRemote in Steamworks SDK 1.63. This node does nothing and returns false on newer SDKs."))
	static bool IsCurrentMusicRemote();

	UFUNCTION(BlueprintCallable, Category = "Steam Integration Kit || SDK Functions || Music Remote", meta = (DeprecatedFunction, DeprecationMessage = "Valve removed ISteamMusicRemote in Steamworks SDK 1.63. This node does nothing and returns false on newer SDKs."))
	static bool CurrentEntryDidChange();

	UFUNCTION(BlueprintCallable, Category = "Steam Integration Kit || SDK Functions || Music Remote", meta = (DeprecatedFunction, DeprecationMessage = "Valve removed ISteamMusicRemote in Steamworks SDK 1.63. This node does nothing and returns false on newer SDKs."))
	static bool CurrentEntryIsAvailable(bool bAvailable);

	UFUNCTION(BlueprintCallable, Category = "Steam Integration Kit || SDK Functions || Music Remote", meta = (DeprecatedFunction, DeprecationMessage = "Valve removed ISteamMusicRemote in Steamworks SDK 1.63. This node does nothing and returns false on newer SDKs."))
	static bool CurrentEntryWillChange();

	UFUNCTION(BlueprintCallable, Category = "Steam Integration Kit || SDK Functions || Music Remote", meta = (DeprecatedFunction, DeprecationMessage = "Valve removed ISteamMusicRemote in Steamworks SDK 1.63. This node does nothing and returns false on newer SDKs."))
	static bool DeregisterSteamMusicRemote();

	UFUNCTION(BlueprintCallable, Category = "Steam Integration Kit || SDK Functions || Music Remote", meta = (DeprecatedFunction, DeprecationMessage = "Valve removed ISteamMusicRemote in Steamworks SDK 1.63. This node does nothing and returns false on newer SDKs."))
	static bool EnableLooped(bool bEnable);

	UFUNCTION(BlueprintCallable, Category = "Steam Integration Kit || SDK Functions || Music Remote", meta = (DeprecatedFunction, DeprecationMessage = "Valve removed ISteamMusicRemote in Steamworks SDK 1.63. This node does nothing and returns false on newer SDKs."))
	static bool EnablePlaylists(bool bEnable);

	UFUNCTION(BlueprintCallable, Category = "Steam Integration Kit || SDK Functions || Music Remote", meta = (DeprecatedFunction, DeprecationMessage = "Valve removed ISteamMusicRemote in Steamworks SDK 1.63. This node does nothing and returns false on newer SDKs."))
	static bool EnablePlayNext(bool bEnable);

	UFUNCTION(BlueprintCallable, Category = "Steam Integration Kit || SDK Functions || Music Remote", meta = (DeprecatedFunction, DeprecationMessage = "Valve removed ISteamMusicRemote in Steamworks SDK 1.63. This node does nothing and returns false on newer SDKs."))
	static bool EnablePlayPrevious(bool bEnable);

	UFUNCTION(BlueprintCallable, Category = "Steam Integration Kit || SDK Functions || Music Remote", meta = (DeprecatedFunction, DeprecationMessage = "Valve removed ISteamMusicRemote in Steamworks SDK 1.63. This node does nothing and returns false on newer SDKs."))
	static bool EnableQueue(bool bEnable);

	UFUNCTION(BlueprintCallable, Category = "Steam Integration Kit || SDK Functions || Music Remote", meta = (DeprecatedFunction, DeprecationMessage = "Valve removed ISteamMusicRemote in Steamworks SDK 1.63. This node does nothing and returns false on newer SDKs."))
	static bool EnableShuffled(bool bEnable);

	UFUNCTION(BlueprintCallable, Category = "Steam Integration Kit || SDK Functions || Music Remote", meta = (DeprecatedFunction, DeprecationMessage = "Valve removed ISteamMusicRemote in Steamworks SDK 1.63. This node does nothing and returns false on newer SDKs."))
	static bool PlaylistDidChange();

	UFUNCTION(BlueprintCallable, Category = "Steam Integration Kit || SDK Functions || Music Remote", meta = (DeprecatedFunction, DeprecationMessage = "Valve removed ISteamMusicRemote in Steamworks SDK 1.63. This node does nothing and returns false on newer SDKs."))
	static bool PlaylistWillChange();

	UFUNCTION(BlueprintCallable, Category = "Steam Integration Kit || SDK Functions || Music Remote", meta = (DeprecatedFunction, DeprecationMessage = "Valve removed ISteamMusicRemote in Steamworks SDK 1.63. This node does nothing and returns false on newer SDKs."))
	static bool QueueDidChange();
	
	UFUNCTION(BlueprintCallable, Category = "Steam Integration Kit || SDK Functions || Music Remote", meta = (DeprecatedFunction, DeprecationMessage = "Valve removed ISteamMusicRemote in Steamworks SDK 1.63. This node does nothing and returns false on newer SDKs."))
	static bool QueueWillChange();

	UFUNCTION(BlueprintCallable, Category = "Steam Integration Kit || SDK Functions || Music Remote", meta = (DeprecatedFunction, DeprecationMessage = "Valve removed ISteamMusicRemote in Steamworks SDK 1.63. This node does nothing and returns false on newer SDKs."))
	static bool RegisterSteamMusicRemote(const FString& Name);

	UFUNCTION(BlueprintCallable, Category = "Steam Integration Kit || SDK Functions || Music Remote", meta = (DeprecatedFunction, DeprecationMessage = "Valve removed ISteamMusicRemote in Steamworks SDK 1.63. This node does nothing and returns false on newer SDKs."))
	static bool ResetPlaylistEntries();

	UFUNCTION(BlueprintCallable, Category = "Steam Integration Kit || SDK Functions || Music Remote", meta = (DeprecatedFunction, DeprecationMessage = "Valve removed ISteamMusicRemote in Steamworks SDK 1.63. This node does nothing and returns false on newer SDKs."))
	static bool ResetQueueEntries();

	UFUNCTION(BlueprintCallable, Category = "Steam Integration Kit || SDK Functions || Music Remote", meta = (DeprecatedFunction, DeprecationMessage = "Valve removed ISteamMusicRemote in Steamworks SDK 1.63. This node does nothing and returns false on newer SDKs."))
	static bool SetCurrentPlaylistEntry(int32 nID);

	UFUNCTION(BlueprintCallable, Category = "Steam Integration Kit || SDK Functions || Music Remote", meta = (DeprecatedFunction, DeprecationMessage = "Valve removed ISteamMusicRemote in Steamworks SDK 1.63. This node does nothing and returns false on newer SDKs."))
	static bool SetCurrentQueueEntry(int32 nID);

	UFUNCTION(BlueprintCallable, Category = "Steam Integration Kit || SDK Functions || Music Remote", meta = (DeprecatedFunction, DeprecationMessage = "Valve removed ISteamMusicRemote in Steamworks SDK 1.63. This node does nothing and returns false on newer SDKs."))
	static bool SetDisplayName(const FString& DisplayName);

	UFUNCTION(BlueprintCallable, Category = "Steam Integration Kit || SDK Functions || Music Remote", meta = (DeprecatedFunction, DeprecationMessage = "Valve removed ISteamMusicRemote in Steamworks SDK 1.63. This node does nothing and returns false on newer SDKs."))
	static bool SetPlaylistEntry(int32 nID, int32 nPosition, const FString& EntryText);

	UFUNCTION(BlueprintCallable, Category = "Steam Integration Kit || SDK Functions || Music Remote", meta = (DeprecatedFunction, DeprecationMessage = "Valve removed ISteamMusicRemote in Steamworks SDK 1.63. This node does nothing and returns false on newer SDKs."))
	static bool SetPNGIcon_64x64(TArray<uint8> PNGData);

	UFUNCTION(BlueprintCallable, Category = "Steam Integration Kit || SDK Functions || Music Remote", meta = (DeprecatedFunction, DeprecationMessage = "Valve removed ISteamMusicRemote in Steamworks SDK 1.63. This node does nothing and returns false on newer SDKs."))
	static bool SetQueueEntry(int32 nID, int32 nPosition, const FString& EntryText);

	UFUNCTION(BlueprintCallable, Category = "Steam Integration Kit || SDK Functions || Music Remote", meta = (DeprecatedFunction, DeprecationMessage = "Valve removed ISteamMusicRemote in Steamworks SDK 1.63. This node does nothing and returns false on newer SDKs."))
	static bool UpdateCurrentEntryCoverArt(TArray<uint8> PNGData);

	UFUNCTION(BlueprintCallable, Category = "Steam Integration Kit || SDK Functions || Music Remote", meta = (DeprecatedFunction, DeprecationMessage = "Valve removed ISteamMusicRemote in Steamworks SDK 1.63. This node does nothing and returns false on newer SDKs."))
	static bool UpdateCurrentEntryElapsedSeconds(int32 nValue);

	UFUNCTION(BlueprintCallable, Category = "Steam Integration Kit || SDK Functions || Music Remote", meta = (DeprecatedFunction, DeprecationMessage = "Valve removed ISteamMusicRemote in Steamworks SDK 1.63. This node does nothing and returns false on newer SDKs."))
	static bool UpdateCurrentEntryText(const FString& Text);

	UFUNCTION(BlueprintCallable, Category = "Steam Integration Kit || SDK Functions || Music Remote", meta = (DeprecatedFunction, DeprecationMessage = "Valve removed ISteamMusicRemote in Steamworks SDK 1.63. This node does nothing and returns false on newer SDKs."))
	static bool UpdateLooped(bool bLooped);

	UFUNCTION(BlueprintCallable, Category = "Steam Integration Kit || SDK Functions || Music Remote", meta = (DeprecatedFunction, DeprecationMessage = "Valve removed ISteamMusicRemote in Steamworks SDK 1.63. This node does nothing and returns false on newer SDKs."))
	static bool UpdatePlaybackStatus(TEnumAsByte<ESIK_AudioPlayback_Status> Status);

	UFUNCTION(BlueprintCallable, Category = "Steam Integration Kit || SDK Functions || Music Remote", meta = (DeprecatedFunction, DeprecationMessage = "Valve removed ISteamMusicRemote in Steamworks SDK 1.63. This node does nothing and returns false on newer SDKs."))
	static bool UpdateShuffled(bool bShuffled);

	UFUNCTION(BlueprintCallable, Category = "Steam Integration Kit || SDK Functions || Music Remote", meta = (DeprecatedFunction, DeprecationMessage = "Valve removed ISteamMusicRemote in Steamworks SDK 1.63. This node does nothing and returns false on newer SDKs."))
	static bool UpdateVolume(float flValue);
};
