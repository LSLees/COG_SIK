// Copyright (c) 2024 Betide Studio. All Rights Reserved.

#include "SIK_ConsumeItem.h"

USIK_ConsumeItem* USIK_ConsumeItem::ConsumeItem(const FString& Key, const int32& AppId, const int64& ItemId,
    const FString& Quantity, const int64& SteamId, const int64& RequestId)
{
    USIK_ConsumeItem* Node = NewObject<USIK_ConsumeItem>();
    Node->Var_Key = Key;
    Node->Var_AppId = AppId;
    Node->Var_ItemId = ItemId;
    Node->Var_Quantity = Quantity;
    Node->Var_SteamId = SteamId;
    Node->Var_RequestId = RequestId;
    return Node;
}

void USIK_ConsumeItem::Activate()
{
    Super::Activate();
    FString URL = FString::Printf(TEXT("%s/IInventoryService/ConsumeItem/v1/"), *APIEndpoint);
    TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
    Request->SetURL(URL);
    Request->SetVerb("POST");
    Request->SetHeader("Content-Type", "application/x-www-form-urlencoded");
    TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject);
    JsonObject->SetStringField(TEXT("key"), Var_Key);
    JsonObject->SetNumberField(TEXT("appid"), Var_AppId);
    JsonObject->SetStringField(TEXT("itemid"), LexToString(Var_ItemId));
    JsonObject->SetStringField(TEXT("quantity"), Var_Quantity);
    JsonObject->SetStringField(TEXT("steamid"), LexToString(Var_SteamId));
    JsonObject->SetStringField(TEXT("requestid"), LexToString(Var_RequestId));
    SendRequest(Request, JsonObject.ToSharedRef());
}
