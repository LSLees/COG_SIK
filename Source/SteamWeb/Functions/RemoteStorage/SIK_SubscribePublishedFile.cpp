// Copyright (c) 2024 Betide Studio. All Rights Reserved.

#include "SIK_SubscribePublishedFile.h"

USIK_SubscribePublishedFile* USIK_SubscribePublishedFile::SubscribePublishedFile(const FString& Key,
    const int64& SteamId, const int32& AppId, const int64& PublishedFileId)
{
    USIK_SubscribePublishedFile* Node = NewObject<USIK_SubscribePublishedFile>();
    Node->Var_Key = Key;
    Node->Var_SteamId = SteamId;
    Node->Var_AppId = AppId;
    Node->Var_PublishedFileId = PublishedFileId;
    return Node;
}

void USIK_SubscribePublishedFile::Activate()
{
    Super::Activate();
    FString URL = FString::Printf(TEXT("%s/ISteamRemoteStorage/SubscribePublishedFile/v1/"), *APIEndpoint);
    TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
    Request->SetURL(URL);
    Request->SetVerb("POST");
    Request->SetHeader("Content-Type", "application/x-www-form-urlencoded");
    TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject);
    JsonObject->SetStringField(TEXT("key"), Var_Key);
    JsonObject->SetStringField(TEXT("steamid"), LexToString(Var_SteamId));
    JsonObject->SetNumberField(TEXT("appid"), Var_AppId);
    JsonObject->SetStringField(TEXT("publishedfileid"), LexToString(Var_PublishedFileId));
    SendRequest(Request, JsonObject.ToSharedRef());
}
