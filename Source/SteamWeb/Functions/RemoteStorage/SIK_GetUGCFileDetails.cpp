// Copyright (c) 2024 Betide Studio. All Rights Reserved.

#include "SIK_GetUGCFileDetails.h"

USIK_GetUGCFileDetails* USIK_GetUGCFileDetails::GetUGCFileDetails(const FString& Key, const int64& SteamId,
    const int64& UgcId, const int32& AppId)
{
    USIK_GetUGCFileDetails* Node = NewObject<USIK_GetUGCFileDetails>();
    Node->Var_Key = Key;
    Node->Var_SteamId = SteamId;
    Node->Var_UgcId = UgcId;
    Node->Var_AppId = AppId;
    return Node;
}

void USIK_GetUGCFileDetails::Activate()
{
    Super::Activate();
    FString URL = FString::Printf(TEXT("%s/ISteamRemoteStorage/GetUGCFileDetails/v1/"), *APIEndpoint);
    TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
    Request->SetURL(URL);
    Request->SetVerb("GET");
    Request->SetHeader("Content-Type", "application/x-www-form-urlencoded");
    TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject);
    if(Var_SteamId != -1)
    {
        JsonObject->SetStringField(TEXT("steamid"), LexToString(Var_SteamId));
    }
    JsonObject->SetStringField(TEXT("ugcid"), LexToString(Var_UgcId));
    JsonObject->SetNumberField(TEXT("appid"), Var_AppId);
    JsonObject->SetStringField(TEXT("key"), Var_Key);
    SendRequest(Request, JsonObject.ToSharedRef());
}
