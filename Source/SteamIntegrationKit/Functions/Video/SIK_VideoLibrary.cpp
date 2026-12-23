// Copyright (c) 2024 Betide Studio. All Rights Reserved.


#include "SIK_VideoLibrary.h"


void USIK_VideoLibrary::GetOPFSettings(FSIK_AppId AppID)
{
#if (WITH_ENGINE_STEAM && ONLINESUBSYSTEMSTEAM_PACKAGE) || (WITH_STEAMKIT && !WITH_ENGINE_STEAM)
	if(!SteamVideo())
	{
		return;
	}
	SteamVideo()->GetOPFSettings(AppID.GetAppID());
#endif
}

bool USIK_VideoLibrary::GetOPFStringForApp(FSIK_AppId AppID, FString& OutString)
{
#if (WITH_ENGINE_STEAM && ONLINESUBSYSTEMSTEAM_PACKAGE) || (WITH_STEAMKIT && !WITH_ENGINE_STEAM)
	if(!SteamVideo())
	{
		return false;
	}
	int32 BufferSize = 1024;
	TArray<char> Buffer;
	Buffer.SetNumZeroed(BufferSize + 1);
	bool bResult = SteamVideo()->GetOPFStringForApp(AppID.GetAppID(), Buffer.GetData(), &BufferSize);
	if(!bResult && BufferSize >= Buffer.Num())
	{
		// The buffer was too small and Steam reported the size it needs
		Buffer.SetNumZeroed(BufferSize + 1);
		bResult = SteamVideo()->GetOPFStringForApp(AppID.GetAppID(), Buffer.GetData(), &BufferSize);
	}
	OutString = bResult ? FString(UTF8_TO_TCHAR(Buffer.GetData())) : FString();
	return bResult;
#else
	return false;
#endif
}

void USIK_VideoLibrary::GetVideoURL(FSIK_AppId AppID)
{
#if (WITH_ENGINE_STEAM && ONLINESUBSYSTEMSTEAM_PACKAGE) || (WITH_STEAMKIT && !WITH_ENGINE_STEAM)
	if(!SteamVideo())
	{
		return;
	}
	SteamVideo()->GetVideoURL(AppID.GetAppID());
#endif
}

bool USIK_VideoLibrary::IsBroadcasting(int32& OutNumViewers)
{
#if (WITH_ENGINE_STEAM && ONLINESUBSYSTEMSTEAM_PACKAGE) || (WITH_STEAMKIT && !WITH_ENGINE_STEAM)
	if(!SteamVideo())
	{
		return false;
	}
	return SteamVideo()->IsBroadcasting(&OutNumViewers);
#else
	return false;
#endif
}
