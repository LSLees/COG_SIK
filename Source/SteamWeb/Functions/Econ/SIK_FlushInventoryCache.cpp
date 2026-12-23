// Copyright (c) 2024 Betide Studio. All Rights Reserved.

#include "SIK_FlushInventoryCache.h"

USIK_FlushInventoryCache* USIK_FlushInventoryCache::FlushInventoryCache(const FString& Key, const int64& SteamId,
    const int32& AppId, const int64& ContextId)
{
    USIK_FlushInventoryCache* Node = NewObject<USIK_FlushInventoryCache>();
    Node->Var_Key = Key;
    Node->Var_SteamId = SteamId;
    Node->Var_AppId = AppId;
    Node->Var_ContextId = ContextId;
    return Node;
}   

void USIK_FlushInventoryCache::Activate()
{
    FString URL = FString::Printf(TEXT("%s/IEconService/FlushInventoryCache/v1/"), *APIEndpoint);
    TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
    Request->SetURL(URL);
    Request->SetVerb("POST");
    Request->SetHeader("Content-Type", "application/x-www-form-urlencoded");
    TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject);
    JsonObject->SetStringField(TEXT("key"), Var_Key);
    JsonObject->SetStringField(TEXT("steamid"), LexToString(Var_SteamId));
    JsonObject->SetNumberField(TEXT("appid"), Var_AppId);
    JsonObject->SetStringField(TEXT("contextid"), LexToString(Var_ContextId));
    SendRequest(Request, JsonObject.ToSharedRef());
}
