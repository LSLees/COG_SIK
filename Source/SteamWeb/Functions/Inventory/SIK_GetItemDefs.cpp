// Copyright (c) 2024 Betide Studio. All Rights Reserved.

#include "SIK_GetItemDefs.h"

USIK_GetItemDefs* USIK_GetItemDefs::GetItemDefs(const FString& Key, const int32& AppId, const FString& ModifiedSince,
    const TArray<int64>& ItemDefIds, const TArray<int64>& WorkshopIds, const int32& CacheMaxAgeSeconds)
{
    USIK_GetItemDefs* Node = NewObject<USIK_GetItemDefs>();
    Node->Var_Key = Key;
    Node->Var_AppId = AppId;
    Node->Var_ModifiedSince = ModifiedSince;
    Node->Var_ItemDefIds = ItemDefIds;
    Node->Var_WorkshopIds = WorkshopIds;
    Node->Var_CacheMaxAgeSeconds = CacheMaxAgeSeconds;
    return Node;
}  

void USIK_GetItemDefs::Activate()
{
    Super::Activate();
    FString URL = FString::Printf(TEXT("%s/IInventoryService/GetItemDefs/v1/"), *APIEndpoint);
    TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
    Request->SetURL(URL);
    Request->SetVerb("GET");
    Request->SetHeader("Content-Type", "application/x-www-form-urlencoded");
    TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject);
    JsonObject->SetStringField(TEXT("key"), Var_Key);
    JsonObject->SetNumberField(TEXT("appid"), Var_AppId);
    JsonObject->SetStringField(TEXT("modifiedsince"), Var_ModifiedSince);
    for (int i = 0; i < Var_ItemDefIds.Num(); i++)
    {
        JsonObject->SetStringField(FString::Printf(TEXT("itemdefids[%d]"), i), LexToString(Var_ItemDefIds[i]));
    }
    for (int i = 0; i < Var_WorkshopIds.Num(); i++)
    {
        JsonObject->SetStringField(FString::Printf(TEXT("workshopids[%d]"), i), LexToString(Var_WorkshopIds[i]));
    }
    if (Var_CacheMaxAgeSeconds != -1)
    {
        JsonObject->SetNumberField(TEXT("cache_max_age_seconds"), Var_CacheMaxAgeSeconds);
    }
    SendRequest(Request, JsonObject.ToSharedRef());
}
