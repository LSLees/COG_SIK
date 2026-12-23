// Copyright (c) 2024 Betide Studio. All Rights Reserved.

#include "SIK_Delete.h"

USIK_Delete* USIK_Delete::Delete(const FString& Key, const int64& PublishedFileId, const int32& AppId)
{
    USIK_Delete* Node = NewObject<USIK_Delete>();
    Node->Var_Key = Key;
    Node->Var_PublishedFileId = PublishedFileId;
    Node->Var_AppId = AppId;
    return Node;
}

void USIK_Delete::Activate()
{
    Super::Activate();
    FString URL = FString::Printf(TEXT("%s/IPublishedFileService/Delete/v1/"), *APIEndpoint);
    TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
    Request->SetURL(URL);
    Request->SetVerb("GET");
    Request->SetHeader("Content-Type", "application/x-www-form-urlencoded");
    TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject);
    JsonObject->SetStringField(TEXT("key"), Var_Key);
    JsonObject->SetStringField(TEXT("publishedfileid"), LexToString(Var_PublishedFileId));
    JsonObject->SetNumberField(TEXT("appid"), Var_AppId);
    SendRequest(Request, JsonObject.ToSharedRef());
}
