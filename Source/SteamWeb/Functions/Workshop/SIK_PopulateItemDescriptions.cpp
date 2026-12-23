// Copyright (c) 2024 Betide Studio. All Rights Reserved.

#include "SIK_PopulateItemDescriptions.h"

USIK_PopulateItemDescriptions* USIK_PopulateItemDescriptions::PopulateItemDescriptions(const FString& Key,
    const int32& AppId, const FString& Languages)
{
    USIK_PopulateItemDescriptions* Node = NewObject<USIK_PopulateItemDescriptions>();
    Node->Var_Key = Key;
    Node->Var_AppId = AppId;
    Node->Var_Languages = Languages;
    return Node;
}

void USIK_PopulateItemDescriptions::Activate()
{
    Super::Activate();
    FString URL = FString::Printf(TEXT("%s/IWorkshopService/PopulateItemDescriptions/v1/"), *APIEndpoint);
    TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
    Request->SetURL(URL);
    Request->SetVerb("POST");
    Request->SetHeader("Content-Type", "application/x-www-form-urlencoded");
    TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject);
    JsonObject->SetStringField(TEXT("key"), Var_Key);
    JsonObject->SetNumberField(TEXT("appid"), Var_AppId);
    JsonObject->SetStringField(TEXT("languages"), Var_Languages);
    SendRequest(Request, JsonObject.ToSharedRef());
}
