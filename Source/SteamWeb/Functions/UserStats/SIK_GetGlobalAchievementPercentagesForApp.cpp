// Copyright (c) 2024 Betide Studio. All Rights Reserved.

#include "SIK_GetGlobalAchievementPercentagesForApp.h"

USIK_GetGlobalAchievementPercentagesForApp* USIK_GetGlobalAchievementPercentagesForApp::
GetGlobalAchievementPercentagesForApp(const int64& GameId)
{
    USIK_GetGlobalAchievementPercentagesForApp* Node = NewObject<USIK_GetGlobalAchievementPercentagesForApp>();
    Node->Var_GameId = GameId;
    return Node;
}

void USIK_GetGlobalAchievementPercentagesForApp::Activate()
{
    Super::Activate();
    FString URL = FString::Printf(TEXT("%s/ISteamUserStats/GetGlobalAchievementPercentagesForApp/v2/"), *APIEndpoint);
    TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
    Request->SetURL(URL);
    Request->SetVerb("GET");
    Request->SetHeader("Content-Type", "application/x-www-form-urlencoded");
    TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject);
    JsonObject->SetStringField(TEXT("gameid"), LexToString(Var_GameId));
    SendRequest(Request, JsonObject.ToSharedRef());
}
