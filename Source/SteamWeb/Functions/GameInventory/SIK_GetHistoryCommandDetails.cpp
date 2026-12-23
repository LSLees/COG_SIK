// Copyright (c) 2024 Betide Studio. All Rights Reserved.

#include "SIK_GetHistoryCommandDetails.h"

USIK_GetHistoryCommandDetails* USIK_GetHistoryCommandDetails::GetHistoryCommandDetails(const FString& Key,
    const int32& AppId, const int64& SteamId, const FString& Command, const int64& ContextId, const FString& Arguments)
{
    USIK_GetHistoryCommandDetails* Node = NewObject<USIK_GetHistoryCommandDetails>();
    Node->Var_Key = Key;
    Node->Var_AppId = AppId;
    Node->Var_SteamId = SteamId;
    Node->Var_Command = Command;
    Node->Var_ContextId = ContextId;
    Node->Var_Arguments = Arguments;
    return Node;
}

void USIK_GetHistoryCommandDetails::Activate()
{
    Super::Activate();
    FString URL = FString::Printf(TEXT("%s/IGameInventory/GetHistoryCommandDetails/v1/"), *APIEndpoint);
    TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
    Request->SetURL(URL);
    Request->SetVerb("GET");
    Request->SetHeader("Content-Type", "application/x-www-form-urlencoded");
    TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject);
    JsonObject->SetStringField(TEXT("key"), Var_Key);
    JsonObject->SetNumberField(TEXT("appid"), Var_AppId);
    JsonObject->SetStringField(TEXT("steamid"), LexToString(Var_SteamId));
    JsonObject->SetStringField(TEXT("command"), Var_Command);
    JsonObject->SetStringField(TEXT("contextid"), LexToString(Var_ContextId));
    JsonObject->SetStringField(TEXT("arguments"), Var_Arguments);
    SendRequest(Request, JsonObject.ToSharedRef());
}
