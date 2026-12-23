// Copyright (c) 2024 Betide Studio. All Rights Reserved.


#include "SIK_RequestVacStatusForUser.h"

USIK_RequestVacStatusForUser* USIK_RequestVacStatusForUser::RequestVacStatusForUser(const FString& Key,
	const int64& SteamId, const int32& AppId, int64 SessionId)
{
	USIK_RequestVacStatusForUser* Proxy = NewObject<USIK_RequestVacStatusForUser>();
	Proxy->Var_Key = Key;
	Proxy->Var_SteamId = SteamId;
	Proxy->Var_AppId = AppId;
	Proxy->Var_SessionId = SessionId;
	return Proxy;
}

void USIK_RequestVacStatusForUser::Activate()
{
	Super::Activate();
	FString URL = FString::Printf(TEXT("%s/ICheatReportingService/RequestVacStatusForUser/v1/"), *APIEndpoint);
	TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
	Request->SetURL(URL);
	Request->SetVerb("POST");
	Request->SetHeader("Content-Type", "application/x-www-form-urlencoded");
	TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject);
	JsonObject->SetStringField(TEXT("key"), Var_Key);
	JsonObject->SetNumberField(TEXT("appid"), Var_AppId);
	JsonObject->SetStringField(TEXT("steamid"), LexToString(Var_SteamId));
	if(Var_SessionId != -1)
	{
		JsonObject->SetStringField(TEXT("session_id"), LexToString(Var_SessionId));
	}
	SendRequest(Request, JsonObject.ToSharedRef());
}
