// Copyright (c) 2024 Betide Studio. All Rights Reserved.

#include "SIK_StartTrade.h"

USIK_StartTrade* USIK_StartTrade::StartTrade(const FString& Key, const int32& AppId, const int64& PartyA,
    const int64& PartyB)
{
    USIK_StartTrade* Node = NewObject<USIK_StartTrade>();
    Node->Var_Key = Key;
    Node->Var_AppId = AppId;
    Node->Var_PartyA = PartyA;
    Node->Var_PartyB = PartyB;
    return Node;
}

void USIK_StartTrade::Activate()
{
    Super::Activate();
    FString URL = FString::Printf(TEXT("%s/ISteamEconomy/StartTrade/v1/"), *APIEndpoint);
    TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
    Request->SetURL(URL);
    Request->SetVerb("GET");
    Request->SetHeader("Content-Type", "application/x-www-form-urlencoded");
    TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject);
    JsonObject->SetStringField(TEXT("key"), Var_Key);
    JsonObject->SetNumberField(TEXT("appid"), Var_AppId);
    JsonObject->SetStringField(TEXT("partya"), LexToString(Var_PartyA));
    JsonObject->SetStringField(TEXT("partyb"), LexToString(Var_PartyB));
    SendRequest(Request, JsonObject.ToSharedRef());
}
