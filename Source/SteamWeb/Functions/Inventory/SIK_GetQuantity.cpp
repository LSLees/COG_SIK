// Copyright (c) 2024 Betide Studio. All Rights Reserved.

#include "SIK_GetQuantity.h"

USIK_GetQuantity* USIK_GetQuantity::GetQuantity(const FString& Key, const int32& AppId, const int64& SteamId,
    const TArray<int64>& ItemDefId, const bool& Force)
{
    USIK_GetQuantity* Node = NewObject<USIK_GetQuantity>();
    Node->Var_Key = Key;
    Node->Var_AppId = AppId;
    Node->Var_SteamId = SteamId;
    Node->Var_ItemDefId = ItemDefId;
    Node->Var_Force = Force;
    return Node;
}

void USIK_GetQuantity::Activate()
{
    Super::Activate();
    FString URL = FString::Printf(TEXT("%s/IInventoryService/GetQuantity/v1/"), *APIEndpoint);
    TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
    Request->SetURL(URL);
    Request->SetVerb("GET");
    Request->SetHeader("Content-Type", "application/x-www-form-urlencoded");
    TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject);
    JsonObject->SetStringField(TEXT("key"), Var_Key);
    JsonObject->SetNumberField(TEXT("appid"), Var_AppId);
    JsonObject->SetStringField(TEXT("steamid"), LexToString(Var_SteamId));
    for (int i = 0; i < Var_ItemDefId.Num(); i++)
    {
        JsonObject->SetStringField(FString::Printf(TEXT("itemdefid[%d]"), i), LexToString(Var_ItemDefId[i]));
    }
    JsonObject->SetBoolField(TEXT("force"), Var_Force);
    SendRequest(Request, JsonObject.ToSharedRef());
}
