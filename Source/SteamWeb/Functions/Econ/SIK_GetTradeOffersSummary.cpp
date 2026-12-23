// Copyright (c) 2024 Betide Studio. All Rights Reserved.

#include "SIK_GetTradeOffersSummary.h"

USIK_GetTradeOffersSummary* USIK_GetTradeOffersSummary::GetTradeOffersSummary(const FString& Key,
    const int32& TimeLastVisit)
{
    USIK_GetTradeOffersSummary* Node = NewObject<USIK_GetTradeOffersSummary>();
    Node->Var_Key = Key;
    Node->Var_TimeLastVisit = TimeLastVisit;
    return Node;
}   

void USIK_GetTradeOffersSummary::Activate()
{
    Super::Activate();
    FString URL = FString::Printf(TEXT("%s/IEconService/GetTradeOffersSummary/v1/"), *APIEndpoint);
    TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
    Request->SetURL(URL);
    Request->SetVerb("GET");
    Request->SetHeader("Content-Type", "application/x-www-form-urlencoded");
    TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject);
    JsonObject->SetStringField(TEXT("key"), Var_Key);
    JsonObject->SetNumberField(TEXT("time_last_visit"), Var_TimeLastVisit);
    SendRequest(Request, JsonObject.ToSharedRef());
}
