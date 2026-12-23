// Copyright (c) 2024 Betide Studio. All Rights Reserved.

#include "SIK_DeleteSession.h"

USIK_DeleteSession* USIK_DeleteSession::DeleteSession(const FString& Key, const int64& SessionId, const int32& AppId,
    const int64& SteamId)
{
    USIK_DeleteSession* Node = NewObject<USIK_DeleteSession>();
    Node->Var_Key = Key;
    Node->Var_SessionId = SessionId;
    Node->Var_AppId = AppId;
    Node->Var_SteamId = SteamId;
    return Node;
}

void USIK_DeleteSession::Activate()
{
    Super::Activate();
    FString URL = FString::Printf(TEXT("%s/IGameNotificationsService/DeleteSession/v1/"), *APIEndpoint);
    TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
    Request->SetURL(URL);
    Request->SetVerb("POST");
    Request->SetHeader("Content-Type", "application/x-www-form-urlencoded");
    TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject);
    JsonObject->SetStringField(TEXT("key"), Var_Key);
    JsonObject->SetStringField(TEXT("sessionid"), LexToString(Var_SessionId));
    JsonObject->SetNumberField(TEXT("appid"), Var_AppId);
    JsonObject->SetStringField(TEXT("steamid"), LexToString(Var_SteamId));
    SendRequest(Request, JsonObject.ToSharedRef());
}
