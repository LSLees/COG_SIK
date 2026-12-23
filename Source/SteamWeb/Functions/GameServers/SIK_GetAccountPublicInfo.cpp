// Copyright (c) 2024 Betide Studio. All Rights Reserved.

#include "SIK_GetAccountPublicInfo.h"

USIK_GetAccountPublicInfo* USIK_GetAccountPublicInfo::GetAccountPublicInfo(const FString& Key, const int64& SteamId)
{
    USIK_GetAccountPublicInfo* Node = NewObject<USIK_GetAccountPublicInfo>();
    Node->Var_Key = Key;
    Node->Var_SteamId = SteamId;
    return Node;
}

void USIK_GetAccountPublicInfo::Activate()
{
    Super::Activate();
    FString URL = FString::Printf(TEXT("%s/IGameServersService/GetAccountPublicInfo/v1/"), *APIEndpoint);
    TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
    Request->SetURL(URL);
    Request->SetVerb("GET");
    TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject);
    JsonObject->SetStringField(TEXT("key"), Var_Key);
    JsonObject->SetStringField(TEXT("steamid"), LexToString(Var_SteamId));
    Request->SetHeader("Content-Type", "application/x-www-form-urlencoded");
    SendRequest(Request, JsonObject.ToSharedRef());
}
