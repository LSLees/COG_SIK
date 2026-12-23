// Copyright (c) 2024 Betide Studio. All Rights Reserved.

#include "SIK_ResetLoginToken.h"

USIK_ResetLoginToken* USIK_ResetLoginToken::ResetLoginToken(const FString& Key, const int64& SteamId)
{
    USIK_ResetLoginToken* Node = NewObject<USIK_ResetLoginToken>();
    Node->Var_Key = Key;
    Node->Var_SteamId = SteamId;
    return Node;
}

void USIK_ResetLoginToken::Activate()
{
    Super::Activate();
    FString URL = FString::Printf(TEXT("%s/IGameServersService/ResetLoginToken/v1/"), *APIEndpoint);
    TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
    Request->SetURL(URL);
    Request->SetVerb("POST");
    Request->SetHeader("Content-Type", "application/x-www-form-urlencoded");
    TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject);
    JsonObject->SetStringField(TEXT("key"), Var_Key);
    JsonObject->SetStringField(TEXT("steamid"), LexToString(Var_SteamId));
    SendRequest(Request, JsonObject.ToSharedRef());
}
