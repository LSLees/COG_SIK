// Copyright (c) 2024 Betide Studio. All Rights Reserved.

#include "SIK_UnsubscribePublishedFile.h"

USIK_UnsubscribePublishedFile* USIK_UnsubscribePublishedFile::UnsubscribePublishedFile(const FString& Key,
    const int64& SteamId, const int32& AppId, const int64& PublishedFileId)
{
    USIK_UnsubscribePublishedFile* Node = NewObject<USIK_UnsubscribePublishedFile>();
    Node->Var_Key = Key;
    Node->Var_SteamId = SteamId;
    Node->Var_AppId = AppId;
    Node->Var_PublishedFileId = PublishedFileId;
    return Node;
}

void USIK_UnsubscribePublishedFile::Activate()
{
    Super::Activate();
    FString URL = FString::Printf(TEXT("%s/ISteamRemoteStorage/UnsubscribePublishedFile/v1/"), *APIEndpoint);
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
