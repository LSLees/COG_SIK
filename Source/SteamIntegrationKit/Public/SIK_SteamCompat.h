// Copyright (c) 2024 Betide Studio. All Rights Reserved.

#pragma once

// Handles Steamworks SDK APIs that were added, renamed or removed between SDK versions.
// Included by SIK_SharedFile.h after the other Steam headers; do not include it directly.
//
// The SDK headers have no version macro, so optional interfaces are detected by header presence
// and individual methods by whether the call compiles.

#include "CoreMinimal.h"

#if (WITH_ENGINE_STEAM && ONLINESUBSYSTEMSTEAM_PACKAGE) || (WITH_STEAMKIT && !WITH_ENGINE_STEAM)

THIRD_PARTY_INCLUDES_START
#if WITH_ENGINE_STEAM
	#if __has_include("steam/isteammusicremote.h")
		#include "steam/isteammusicremote.h"
		#define SIK_WITH_STEAM_MUSIC_REMOTE 1
	#endif
	#if __has_include("steam/isteamtimeline.h")
		#include "steam/isteamtimeline.h"
		#define SIK_WITH_STEAM_TIMELINE 1
	#endif
#else
	#if __has_include("isteammusicremote.h")
		#include "isteammusicremote.h"
		#define SIK_WITH_STEAM_MUSIC_REMOTE 1
	#endif
	#if __has_include("isteamtimeline.h")
		#include "isteamtimeline.h"
		#define SIK_WITH_STEAM_TIMELINE 1
	#endif
#endif
THIRD_PARTY_INCLUDES_END

#endif

// ISteamMusicRemote: removed in SDK 1.63.
#ifndef SIK_WITH_STEAM_MUSIC_REMOTE
#define SIK_WITH_STEAM_MUSIC_REMOTE 0
#endif

// ISteamTimeline: added in SDK 1.60.
#ifndef SIK_WITH_STEAM_TIMELINE
#define SIK_WITH_STEAM_TIMELINE 0
#endif

// SetPersonaNameResponse_t: removed in SDK 1.62. No header or macro identifies 1.62, so this follows
// the 1.63 check. If you build against exactly SDK 1.62, define this as 0 in SteamIntegrationKit.Build.cs.
#ifndef SIK_WITH_STEAM_PERSONA_NAME_RESPONSE
#define SIK_WITH_STEAM_PERSONA_NAME_RESPONSE SIK_WITH_STEAM_MUSIC_REMOTE
#endif

#if (WITH_ENGINE_STEAM && ONLINESUBSYSTEMSTEAM_PACKAGE) || (WITH_STEAMKIT && !WITH_ENGINE_STEAM)

// Each helper has two overloads. Callers pass 0 as the last argument, which prefers the "int" overload;
// that overload drops out when the SDK lacks the method, leaving the "long" one.
namespace SIKSteamCompat
{
	// SDK 1.60 and older.
	template <typename StatsType>
	auto RequestCurrentStats(StatsType* Stats, int) -> decltype(Stats->RequestCurrentStats())
	{
		return Stats->RequestCurrentStats();
	}

	// Removed in SDK 1.61: the Steam client syncs the user's stats before the game starts. The old call
	// returned false only when no user was logged on, so keep that meaning.
	template <typename StatsType>
	bool RequestCurrentStats(StatsType* Stats, long)
	{
		return SteamUser() != nullptr && SteamUser()->BLoggedOn();
	}

	// SDK 1.61 and older.
	template <typename FriendsType>
	auto SetPersonaName(FriendsType* Friends, const char* PersonaName, int) -> decltype(Friends->SetPersonaName(PersonaName))
	{
		return Friends->SetPersonaName(PersonaName);
	}

	// Removed in SDK 1.62: report an invalid call so the caller takes its failure path.
	template <typename FriendsType>
	SteamAPICall_t SetPersonaName(FriendsType* Friends, const char* PersonaName, long)
	{
		return k_uAPICallInvalid;
	}

	// SDK 1.61 and older.
	template <typename FriendsType>
	auto GetUserRestrictions(FriendsType* Friends, int) -> decltype(Friends->GetUserRestrictions())
	{
		return Friends->GetUserRestrictions();
	}

	// Removed in SDK 1.62: 0 was k_nUserRestrictionNone, "no known chat/content restriction".
	template <typename FriendsType>
	uint32 GetUserRestrictions(FriendsType* Friends, long)
	{
		return 0;
	}

#if SIK_WITH_STEAM_TIMELINE
	// SDK 1.60.
	template <typename TimelineType>
	auto SetTimelineStateDescription(TimelineType* Timeline, const char* Description, float TimeDelta, int)
		-> decltype(Timeline->SetTimelineStateDescription(Description, TimeDelta))
	{
		Timeline->SetTimelineStateDescription(Description, TimeDelta);
	}

	// Renamed in SDK 1.61.
	template <typename TimelineType>
	void SetTimelineStateDescription(TimelineType* Timeline, const char* Description, float TimeDelta, long)
	{
		Timeline->SetTimelineTooltip(Description, TimeDelta);
	}

	// SDK 1.60.
	template <typename TimelineType>
	auto ClearTimelineStateDescription(TimelineType* Timeline, float TimeDelta, int)
		-> decltype(Timeline->ClearTimelineStateDescription(TimeDelta))
	{
		Timeline->ClearTimelineStateDescription(TimeDelta);
	}

	// Renamed in SDK 1.61.
	template <typename TimelineType>
	void ClearTimelineStateDescription(TimelineType* Timeline, float TimeDelta, long)
	{
		Timeline->ClearTimelineTooltip(TimeDelta);
	}

	// SDK 1.60.
	template <typename TimelineType>
	auto AddTimelineEvent(TimelineType* Timeline, const char* Icon, const char* Title, const char* Description, uint32 Priority,
		float StartOffsetSeconds, float DurationSeconds, ETimelineEventClipPriority PossibleClip, int)
		-> decltype(Timeline->AddTimelineEvent(Icon, Title, Description, Priority, StartOffsetSeconds, DurationSeconds, PossibleClip))
	{
		Timeline->AddTimelineEvent(Icon, Title, Description, Priority, StartOffsetSeconds, DurationSeconds, PossibleClip);
	}

	// Split in two in SDK 1.61. Note that the icon moved from the first to the third parameter.
	template <typename TimelineType>
	void AddTimelineEvent(TimelineType* Timeline, const char* Icon, const char* Title, const char* Description, uint32 Priority,
		float StartOffsetSeconds, float DurationSeconds, ETimelineEventClipPriority PossibleClip, long)
	{
		if (DurationSeconds > 0.f)
		{
			Timeline->AddRangeTimelineEvent(Title, Description, Icon, Priority, StartOffsetSeconds, DurationSeconds, PossibleClip);
		}
		else
		{
			Timeline->AddInstantaneousTimelineEvent(Title, Description, Icon, Priority, StartOffsetSeconds, PossibleClip);
		}
	}
#endif
}

#endif
