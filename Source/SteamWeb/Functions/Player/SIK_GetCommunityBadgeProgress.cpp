// Copyright (c) 2024 Betide Studio. All Rights Reserved.

#include "SIK_GetCommunityBadgeProgress.h"

USIK_GetCommunityBadgeProgress* USIK_GetCommunityBadgeProgress::GetCommunityBadgeProgress(const FString& Key,
    const int64& SteamId, const int32& BadgeId)
{
    USIK_GetCommunityBadgeProgress* Node = NewObject<USIK_GetCommunityBadgeProgress>();
    Node->Var_Key = Key;
    Node->Var_SteamId = SteamId;
    Node->Var_BadgeId = BadgeId;
    return Node;
}

void USIK_GetCommunityBadgeProgress::Activate()
{
    Super::Activate();
    FString URL = FString::Printf(TEXT("%s/IPlayerService/GetCommunityBadgeProgress/v1/"), *APIEndpoint);
    TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
    Request->SetURL(URL);
    Request->SetVerb("GET");
    Request->SetHeader("Content-Type", "application/x-www-form-urlencoded");
    TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject);
    JsonObject->SetStringField(TEXT("key"), Var_Key);
    JsonObject->SetStringField(TEXT("steamid"), LexToString(Var_SteamId));
    JsonObject->SetNumberField(TEXT("badgeid"), Var_BadgeId);
    SendRequest(Request, JsonObject.ToSharedRef());
}
