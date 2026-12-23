// Copyright (c) 2024 Betide Studio. All Rights Reserved.

#include "SIK_SupportGetAssetHistory.h"

USIK_SupportGetAssetHistory* USIK_SupportGetAssetHistory::SupportGetAssetHistory(const FString& Key, const int32& AppId,
    const int64& AssetId, const int64& ContextId)
{
    USIK_SupportGetAssetHistory* Node = NewObject<USIK_SupportGetAssetHistory>();
    Node->Var_Key = Key;
    Node->Var_AppId = AppId;
    Node->Var_AssetId = AssetId;
    Node->Var_ContextId = ContextId;
    return Node;
}

void USIK_SupportGetAssetHistory::Activate()
{
    Super::Activate();
    FString URL = FString::Printf(TEXT("%s/IGameInventory/SupportGetAssetHistory/v1/"), *APIEndpoint);
    TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
    Request->SetURL(URL);
    Request->SetVerb("GET");
    Request->SetHeader("Content-Type", "application/x-www-form-urlencoded");
    TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject);
    JsonObject->SetStringField(TEXT("key"), Var_Key);
    JsonObject->SetNumberField(TEXT("appid"), Var_AppId);
    JsonObject->SetStringField(TEXT("assetid"), LexToString(Var_AssetId));
    JsonObject->SetStringField(TEXT("contextid"), LexToString(Var_ContextId));
    SendRequest(Request, JsonObject.ToSharedRef());
}
