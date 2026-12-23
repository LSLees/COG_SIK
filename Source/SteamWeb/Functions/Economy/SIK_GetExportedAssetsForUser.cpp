// Copyright (c) 2024 Betide Studio. All Rights Reserved.

#include "SIK_GetExportedAssetsForUser.h"

USIK_GetExportedAssetsForUser* USIK_GetExportedAssetsForUser::GetExportedAssetsForUser(const FString& Key,
    const int64& SteamId, const int32& AppId, const int64& ContextId)
{
    USIK_GetExportedAssetsForUser* Node = NewObject<USIK_GetExportedAssetsForUser>();
    Node->Var_Key = Key;
    Node->Var_SteamId = SteamId;
    Node->Var_AppId = AppId;
    Node->Var_ContextId = ContextId;
    return Node;
}

void USIK_GetExportedAssetsForUser::Activate()
{
    Super::Activate();
    FString URL = FString::Printf(TEXT("%s/ISteamEconomy/GetExportedAssetsForUser/v1/"), *APIEndpoint);
    TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
    Request->SetURL(URL);
    Request->SetVerb("GET");
    Request->SetHeader("Content-Type", "application/x-www-form-urlencoded");
    TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject);
    JsonObject->SetStringField(TEXT("key"), Var_Key);
    JsonObject->SetStringField(TEXT("steamid"), LexToString(Var_SteamId));
    JsonObject->SetNumberField(TEXT("appid"), Var_AppId);
    JsonObject->SetStringField(TEXT("contextid"), LexToString(Var_ContextId));
    SendRequest(Request, JsonObject.ToSharedRef());
}
