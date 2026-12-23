// Copyright (c) 2024 Betide Studio. All Rights Reserved.


#include "SIK_PostGameDataFrame.h"

USIK_PostGameDataFrame* USIK_PostGameDataFrame::PostGameDataFrame(const FString& Key, const int32& AppID,
                                                                  const int64& SteamID, const int64& BroadcastId, const FString& FrameData)
{
	USIK_PostGameDataFrame* Proxy = NewObject<USIK_PostGameDataFrame>();
	Proxy->Var_Key = Key;
	Proxy->Var_AppID = AppID;
	Proxy->Var_SteamID = SteamID;
	Proxy->Var_BroadcastId = BroadcastId;
	Proxy->Var_FrameData = FrameData;
	return Proxy;
}

void USIK_PostGameDataFrame::Activate()
{
	Super::Activate();
	FString URL = FString::Printf(TEXT("%s/IBroadcastService/PostGameDataFrame/v1/"), *APIEndpoint);
	TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
	Request->SetURL(URL);
	Request->SetVerb("POST");
	Request->SetHeader("Content-Type", "application/x-www-form-urlencoded");
	TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject);
	JsonObject->SetStringField(TEXT("key"), Var_Key);
	JsonObject->SetNumberField(TEXT("appid"), Var_AppID);
	JsonObject->SetStringField(TEXT("steamid"), LexToString(Var_SteamID));
	JsonObject->SetStringField(TEXT("broadcast_id"), LexToString(Var_BroadcastId));
	JsonObject->SetStringField(TEXT("frame_data"), Var_FrameData);
	SendRequest(Request, JsonObject.ToSharedRef());
}
