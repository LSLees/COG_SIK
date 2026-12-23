// Copyright (c) 2024 Betide Studio. All Rights Reserved.

#include "SIK_UpdateTags.h"

USIK_UpdateTags* USIK_UpdateTags::UpdateTags(const FString& Key, const int64& PublishedFileId, const int32& AppId,
    const FString& AddTags, const FString& RemoveTags)
{
    USIK_UpdateTags* Node = NewObject<USIK_UpdateTags>();
    Node->Var_Key = Key;
    Node->Var_PublishedFileId = PublishedFileId;
    Node->Var_AppId = AppId;
    Node->Var_AddTags = AddTags;
    Node->Var_RemoveTags = RemoveTags;
    return Node;
}

void USIK_UpdateTags::Activate()
{
    Super::Activate();
    FString URL = FString::Printf(TEXT("%s/IPublishedFileService/UpdateTags/v1/"), *APIEndpoint);
    TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
    Request->SetURL(URL);
    Request->SetVerb("POST");
    Request->SetHeader("Content-Type", "application/x-www-form-urlencoded");
    TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject);
    JsonObject->SetStringField(TEXT("key"), Var_Key);
    JsonObject->SetStringField(TEXT("publishedfileid"), LexToString(Var_PublishedFileId));
    JsonObject->SetNumberField(TEXT("appid"), Var_AppId);
    if(Var_AddTags.Len() > 0)
    {
        JsonObject->SetStringField(TEXT("add_tags"), Var_AddTags);
    }
    if(Var_RemoveTags.Len() > 0)
    {
        JsonObject->SetStringField(TEXT("remove_tags"), Var_RemoveTags);
    }
    SendRequest(Request, JsonObject.ToSharedRef());
}
