// Copyright (c) 2024 Betide Studio. All Rights Reserved.

#include "SIK_GetTradeOffer.h"

USIK_GetTradeOffer* USIK_GetTradeOffer::GetTradeOffer(const FString& Key, const int64& TradeOfferId,
    const FString& Language)
{
    USIK_GetTradeOffer* Node = NewObject<USIK_GetTradeOffer>();
    Node->Var_Key = Key;
    Node->Var_TradeOfferId = TradeOfferId;
    Node->Var_Language = Language;
    return Node;
}

void USIK_GetTradeOffer::Activate()
{
    Super::Activate();
    FString URL = FString::Printf(TEXT("%s/IEconService/GetTradeOffer/v1/"), *APIEndpoint);
    TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
    Request->SetURL(URL);
    Request->SetVerb("GET");
    Request->SetHeader("Content-Type", "application/x-www-form-urlencoded");
    TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject);
    JsonObject->SetStringField(TEXT("key"), Var_Key);
    JsonObject->SetStringField(TEXT("tradeofferid"), LexToString(Var_TradeOfferId));
    JsonObject->SetStringField(TEXT("language"), Var_Language);
    SendRequest(Request, JsonObject.ToSharedRef());
}
