// Copyright (c) 2024 Betide Studio. All Rights Reserved.

#include "SIK_GetMarketEligibility.h"

USIK_GetMarketEligibility* USIK_GetMarketEligibility::GetMarketEligibility(const FString& Key, const int64& SteamId)
{
    USIK_GetMarketEligibility* Node = NewObject<USIK_GetMarketEligibility>();
    Node->Var_Key = Key;
    Node->Var_SteamId = SteamId;
    return Node;
}

void USIK_GetMarketEligibility::Activate()
{
    Super::Activate();
    FString URL = FString::Printf(TEXT("%s/IEconMarketService/GetMarketEligibility/v1/"), *APIEndpoint);
    TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
    Request->SetURL(URL);
    Request->SetVerb("GET");
    Request->SetHeader("Content-Type", "application/x-www-form-urlencoded");
    TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject);
    JsonObject->SetStringField(TEXT("key"), Var_Key);
    JsonObject->SetStringField(TEXT("steamid"), LexToString(Var_SteamId));
    SendRequest(Request, JsonObject.ToSharedRef());
}
