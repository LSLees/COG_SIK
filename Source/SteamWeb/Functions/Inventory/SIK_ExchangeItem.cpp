// Copyright (c) 2024 Betide Studio. All Rights Reserved.

#include "SIK_ExchangeItem.h"

USIK_ExchangeItem* USIK_ExchangeItem::ExchangeItem(const FString& Key, const int32& AppId, const int64& SteamId,
    const TArray<int64>& MaterialsItemId, const TArray<int32>& MaterialsQuantity, const int64& OutputItemDefId)
{
    USIK_ExchangeItem* Node = NewObject<USIK_ExchangeItem>();
    Node->Var_Key = Key;
    Node->Var_AppId = AppId;
    Node->Var_SteamId = SteamId;
    Node->Var_MaterialsItemId = MaterialsItemId;
    Node->Var_MaterialsQuantity = MaterialsQuantity;
    Node->Var_OutputItemDefId = OutputItemDefId;
    return Node;
}

void USIK_ExchangeItem::Activate()
{
    Super::Activate();
    if (Var_MaterialsItemId.Num() != Var_MaterialsQuantity.Num())
    {
        OnResponse.Broadcast(false, FSIK_BaseWebApiResponse(-1, "Materials Item Id and Materials Quantity must have the same number of entries"));
        DestroyAsyncTask();
        return;
    }
    FString URL = FString::Printf(TEXT("%s/IInventoryService/ExchangeItem/v1/"), *APIEndpoint);
    TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
    Request->SetURL(URL);
    Request->SetVerb("POST");
    Request->SetHeader("Content-Type", "application/x-www-form-urlencoded");
    TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject);
    JsonObject->SetStringField(TEXT("key"), Var_Key);
    JsonObject->SetNumberField(TEXT("appid"), Var_AppId);
    JsonObject->SetStringField(TEXT("steamid"), LexToString(Var_SteamId));
    for (int i = 0; i < Var_MaterialsItemId.Num(); i++)
    {
        JsonObject->SetStringField(FString::Printf(TEXT("materialsitemid[%d]"), i), LexToString(Var_MaterialsItemId[i]));
        JsonObject->SetNumberField(FString::Printf(TEXT("materialsquantity[%d]"), i), Var_MaterialsQuantity[i]);
    }
    JsonObject->SetStringField(TEXT("outputitemdefid"), LexToString(Var_OutputItemDefId));
    SendRequest(Request, JsonObject.ToSharedRef());
}
