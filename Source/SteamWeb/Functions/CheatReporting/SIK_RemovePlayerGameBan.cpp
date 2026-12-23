// Copyright (c) 2024 Betide Studio. All Rights Reserved.


#include "SIK_RemovePlayerGameBan.h"

USIK_RemovePlayerGameBan* USIK_RemovePlayerGameBan::RemovePlayerGameBan(const FString& Key, const int64& SteamID,
	const int32& AppID)
{
	USIK_RemovePlayerGameBan* Proxy = NewObject<USIK_RemovePlayerGameBan>();
	Proxy->Var_Key = Key;
	Proxy->Var_SteamID = SteamID;
	Proxy->Var_AppID = AppID;
	return Proxy;
}

void USIK_RemovePlayerGameBan::Activate()
{
	Super::Activate();
	FString URL = FString::Printf(TEXT("%s/ICheatReportingService/RemovePlayerGameBan/v1/"), *APIEndpoint);
	TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
	Request->SetURL(URL);
	Request->SetVerb("POST");
	Request->SetHeader("Content-Type", "application/x-www-form-urlencoded");
	TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject);
	JsonObject->SetStringField(TEXT("key"), Var_Key);
	JsonObject->SetNumberField(TEXT("appid"), Var_AppID);
	JsonObject->SetStringField(TEXT("steamid"), LexToString(Var_SteamID));
	SendRequest(Request, JsonObject.ToSharedRef());
}
