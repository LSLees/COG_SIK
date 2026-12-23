// Copyright (c) 2024 Betide Studio. All Rights Reserved.

#include "SIK_FlushAssetAppearanceCache.h"

USIK_FlushAssetAppearanceCache* USIK_FlushAssetAppearanceCache::FlushAssetAppearanceCache(const FString& Key,
    const int32& AppId)
{
    USIK_FlushAssetAppearanceCache* Node = NewObject<USIK_FlushAssetAppearanceCache>();
    Node->Var_Key = Key;
    Node->Var_AppId = AppId;
    return Node;
}   

void USIK_FlushAssetAppearanceCache::Activate()
{
    Super::Activate();
    FString URL = FString::Printf(TEXT("%s/IEconService/FlushAssetAppearanceCache/v1/"), *APIEndpoint);
    TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
    Request->SetURL(URL);
    Request->SetVerb("POST");
    Request->SetHeader("Content-Type", "application/x-www-form-urlencoded");
    TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject);
    JsonObject->SetStringField(TEXT("key"), Var_Key);
    JsonObject->SetNumberField(TEXT("appid"), Var_AppId);
    SendRequest(Request, JsonObject.ToSharedRef());
}
