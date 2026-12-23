// Copyright (c) 2024 Betide Studio. All Rights Reserved.

#include "SIK_GetSingleGamePlaytime.h"

USIK_GetSingleGamePlaytime* USIK_GetSingleGamePlaytime::GetSingleGamePlaytime(const FString& Key, const int64& SteamId,
    const int32& AppId)
{
    USIK_GetSingleGamePlaytime* Node = NewObject<USIK_GetSingleGamePlaytime>();
    Node->Var_Key = Key;
    Node->Var_SteamId = SteamId;
    Node->Var_AppId = AppId;
    return Node;
}

void USIK_GetSingleGamePlaytime::Activate()
{
    Super::Activate();
    FString URL = FString::Printf(TEXT("%s/IPlayerService/GetSingleGamePlaytime/v1/"), *APIEndpoint);
    TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
    Request->SetURL(URL);
    Request->SetVerb("GET");
    Request->SetHeader("Content-Type", "application/x-www-form-urlencoded");
    TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject);
    JsonObject->SetStringField(TEXT("key"), Var_Key);
    JsonObject->SetStringField(TEXT("steamid"), LexToString(Var_SteamId));
    JsonObject->SetNumberField(TEXT("appid"), Var_AppId);
    SendRequest(Request, JsonObject.ToSharedRef());
}
