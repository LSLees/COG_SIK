// Copyright (c) 2024 Betide Studio. All Rights Reserved.

#include "SIK_GetBadges.h"

USIK_GetBadges* USIK_GetBadges::GetBadges(const FString& Key, const int64& SteamId)
{
    USIK_GetBadges* Node = NewObject<USIK_GetBadges>();
    Node->Var_Key = Key;
    Node->Var_SteamId = SteamId;
    return Node;
}

void USIK_GetBadges::Activate()
{
    Super::Activate();
    FString URL = FString::Printf(TEXT("%s/IPlayerService/GetBadges/v1/"), *APIEndpoint);
    TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
    Request->SetURL(URL);
    Request->SetVerb("GET");
    Request->SetHeader("Content-Type", "application/x-www-form-urlencoded");
    TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject);
    JsonObject->SetStringField(TEXT("key"), Var_Key);
    JsonObject->SetStringField(TEXT("steamid"), LexToString(Var_SteamId));
    SendRequest(Request, JsonObject.ToSharedRef());
}
