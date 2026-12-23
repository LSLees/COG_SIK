// Copyright (c) 2024 Betide Studio. All Rights Reserved.

#include "SIK_RemoveUserFromLobby.h"

USIK_RemoveUserFromLobby* USIK_RemoveUserFromLobby::RemoveUserFromLobby(const FString& Key, const int32& AppId,
    const int64& SteamIdToRemove, const int64& SteamIdLobby, const FString& InputJson)
{
    USIK_RemoveUserFromLobby* Node = NewObject<USIK_RemoveUserFromLobby>();
    Node->Var_Key = Key;
    Node->Var_AppId = AppId;
    Node->Var_SteamIdToRemove = SteamIdToRemove;
    Node->Var_SteamIdLobby = SteamIdLobby;
    Node->Var_InputJson = InputJson;
    return Node;
}

void USIK_RemoveUserFromLobby::Activate()
{
    Super::Activate();
    FString URL = FString::Printf(TEXT("%s/ILobbyMatchmakingService/RemoveUserFromLobby/v1/"), *APIEndpoint);
    TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
    Request->SetURL(URL);
    Request->SetVerb("POST");
    Request->SetHeader("Content-Type", "application/x-www-form-urlencoded");
    TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject);
    JsonObject->SetStringField(TEXT("key"), Var_Key);
    JsonObject->SetNumberField(TEXT("appid"), Var_AppId);
    JsonObject->SetStringField(TEXT("steamid_to_remove"), LexToString(Var_SteamIdToRemove));
    JsonObject->SetStringField(TEXT("steamid_lobby"), LexToString(Var_SteamIdLobby));
    if (!Var_InputJson.IsEmpty())
    {
        JsonObject->SetStringField(TEXT("input_json"), Var_InputJson);
    }
    SendRequest(Request, JsonObject.ToSharedRef());
}
