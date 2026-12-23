// Copyright (c) 2024 Betide Studio. All Rights Reserved.

#include "SIK_GetAccountList.h"

USIK_GetAccountList* USIK_GetAccountList::GetAccountList(const FString& Key)
{
    USIK_GetAccountList* Node = NewObject<USIK_GetAccountList>();
    Node->Var_Key = Key;
    return Node;
}

void USIK_GetAccountList::Activate()
{
    Super::Activate();
    FString URL = FString::Printf(TEXT("%s/IGameServersService/GetAccountList/v1/"), *APIEndpoint);
    TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
    Request->SetURL(URL);
    Request->SetVerb("GET");
    TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject);
    JsonObject->SetStringField(TEXT("key"), Var_Key);
    Request->SetHeader("Content-Type", "application/x-www-form-urlencoded");
    SendRequest(Request, JsonObject.ToSharedRef());
}
