// Copyright (c) 2024 Betide Studio. All Rights Reserved.

#include "SIK_GetPlayerAchievements.h"

USIK_GetPlayerAchievements* USIK_GetPlayerAchievements::GetPlayerAchievements(const FString& Key, const int64& SteamId,
    const int32& AppId, const FString& Language)
{
    USIK_GetPlayerAchievements* Node = NewObject<USIK_GetPlayerAchievements>();
    Node->Var_Key = Key;
    Node->Var_SteamId = SteamId;
    Node->Var_AppId = AppId;
    Node->Var_Language = Language;
    return Node;
}

void USIK_GetPlayerAchievements::Activate()
{
    Super::Activate();
    FString URL = FString::Printf(TEXT("%s/ISteamUserStats/GetPlayerAchievements/v1/"), *APIEndpoint);
    TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
    Request->SetURL(URL);
    Request->SetVerb("GET");
    Request->SetHeader("Content-Type", "application/x-www-form-urlencoded");
    TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject);
    JsonObject->SetStringField(TEXT("key"), Var_Key);
    JsonObject->SetStringField(TEXT("steamid"), LexToString(Var_SteamId));
    JsonObject->SetNumberField(TEXT("appid"), Var_AppId);
    JsonObject->SetStringField(TEXT("l"), Var_Language);
    SendRequest(Request, JsonObject.ToSharedRef());
}
