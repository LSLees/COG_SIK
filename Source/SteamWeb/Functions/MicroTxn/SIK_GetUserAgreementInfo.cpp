// Copyright (c) 2024 Betide Studio. All Rights Reserved.

#include "SIK_GetUserAgreementInfo.h"

USIK_GetUserAgreementInfo* USIK_GetUserAgreementInfo::GetUserAgreementInfo(const FString& Key, const int64& SteamId,
    const int32& AppId, bool bUseSandBox)
{
    USIK_GetUserAgreementInfo* Node = NewObject<USIK_GetUserAgreementInfo>();
    Node->Var_Key = Key;
    Node->Var_SteamId = SteamId;
    Node->Var_AppId = AppId;
    Node->Var_bUseSandBox = bUseSandBox;
    return Node;
}

void USIK_GetUserAgreementInfo::Activate()
{
    Super::Activate();
    FString URL = FString::Printf(TEXT("%s/%s/GetUserAgreementInfo/v2/"), *APIEndpoint, Var_bUseSandBox ? TEXT("ISteamMicroTxnSandbox") : TEXT("ISteamMicroTxn"));
    TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
    Request->SetURL(URL);
    Request->SetVerb("GET");
    Request->SetHeader("Content-Type", "application/x-www-form-urlencoded");
    TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject);
    JsonObject->SetStringField(TEXT("key"), Var_Key);
    JsonObject->SetStringField(TEXT("steamid"), LexToString(Var_SteamId));
    JsonObject->SetNumberField(TEXT("appid"), Var_AppId);
    SendRequest(Request, JsonObject.ToSharedRef());
}
