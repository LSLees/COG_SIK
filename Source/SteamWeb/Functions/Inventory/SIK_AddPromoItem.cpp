// Copyright (c) 2024 Betide Studio. All Rights Reserved.

#include "SIK_AddPromoItem.h"

USIK_AddPromoItem* USIK_AddPromoItem::AddPromoItem(const FString& Key, const int32& AppId, const int64& ItemDefId,
    const int64& SteamId, FSIK_AddPromoItemOptional Optional)
{
    USIK_AddPromoItem* Node = NewObject<USIK_AddPromoItem>();
    Node->Var_Key = Key;
    Node->Var_AppId = AppId;
    Node->Var_ItemDefId = ItemDefId;
    Node->Var_SteamId = SteamId;
    Node->Var_Optional = Optional;
    return Node;
}

void USIK_AddPromoItem::Activate()
{
    Super::Activate();
    FString URL = FString::Printf(TEXT("%s/IInventoryService/AddPromoItem/v1/"), *APIEndpoint);
    TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
    Request->SetURL(URL);
    Request->SetVerb("POST");
    Request->SetHeader("Content-Type", "application/x-www-form-urlencoded");
    TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject);
    JsonObject->SetStringField(TEXT("key"), Var_Key);
    JsonObject->SetNumberField(TEXT("appid"), Var_AppId);
    JsonObject->SetStringField(TEXT("itemdefid"), LexToString(Var_ItemDefId));
    JsonObject->SetStringField(TEXT("steamid"), LexToString(Var_SteamId));
    JsonObject->SetBoolField(TEXT("notify"), Var_Optional.bNotify);
    if(Var_Optional.RequestId != -1)
    {
        JsonObject->SetStringField(TEXT("requestid"), LexToString(Var_Optional.RequestId));
    }
    SendRequest(Request, JsonObject.ToSharedRef());
}
