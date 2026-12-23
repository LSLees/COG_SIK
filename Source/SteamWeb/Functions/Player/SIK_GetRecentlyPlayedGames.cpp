// Copyright (c) 2024 Betide Studio. All Rights Reserved.

#include "SIK_GetRecentlyPlayedGames.h"

USIK_GetRecentlyPlayedGames* USIK_GetRecentlyPlayedGames::GetRecentlyPlayedGames(const FString& Key,
    const int64& SteamId, const int32& Count)
{
    USIK_GetRecentlyPlayedGames* Node = NewObject<USIK_GetRecentlyPlayedGames>();
    Node->Var_Key = Key;
    Node->Var_SteamId = SteamId;
    Node->Var_Count = Count;
    return Node;
}

void USIK_GetRecentlyPlayedGames::Activate()
{
    Super::Activate();
    FString URL = FString::Printf(TEXT("%s/IPlayerService/GetRecentlyPlayedGames/v1/"), *APIEndpoint);
    TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
    Request->SetURL(URL);
    Request->SetVerb("GET");
    Request->SetHeader("Content-Type", "application/x-www-form-urlencoded");
    TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject);
    JsonObject->SetStringField(TEXT("key"), Var_Key);
    JsonObject->SetStringField(TEXT("steamid"), LexToString(Var_SteamId));
    JsonObject->SetNumberField(TEXT("count"), Var_Count);
    SendRequest(Request, JsonObject.ToSharedRef());
}
