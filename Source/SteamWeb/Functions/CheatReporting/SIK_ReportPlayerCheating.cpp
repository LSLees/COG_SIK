// Copyright (c) 2024 Betide Studio. All Rights Reserved.


#include "SIK_ReportPlayerCheating.h"

USIK_ReportPlayerCheating* USIK_ReportPlayerCheating::ReportPlayerCheating(const FString& Key, const int64& SteamId,
	const int32& AppId, FSIK_PlayerCheatingOptional Optional)
{
	USIK_ReportPlayerCheating* Proxy = NewObject<USIK_ReportPlayerCheating>();
	Proxy->Var_Key = Key;
	Proxy->Var_SteamId = SteamId;
	Proxy->Var_AppId = AppId;
	Proxy->Var_Optional = Optional;
	return Proxy;
}

void USIK_ReportPlayerCheating::Activate()
{
	Super::Activate();
	FString URL = FString::Printf(TEXT("%s/ICheatReportingService/ReportPlayerCheating/v1/"), *APIEndpoint);
	TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
	Request->SetURL(URL);
	Request->SetVerb("POST");
	Request->SetHeader("Content-Type", "application/x-www-form-urlencoded");
	TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject);
	JsonObject->SetStringField(TEXT("key"), Var_Key);
	JsonObject->SetNumberField(TEXT("appid"), Var_AppId);
	JsonObject->SetStringField(TEXT("steamid"), LexToString(Var_SteamId));
	if(Var_Optional.SteamIdReporter != -1)
	{
		JsonObject->SetStringField(TEXT("steamidreporter"), LexToString(Var_Optional.SteamIdReporter));
	}
	if(Var_Optional.AppData != -1)
	{
		JsonObject->SetStringField(TEXT("appdata"), LexToString(Var_Optional.AppData));
	}
	if(Var_Optional.bHeuristic)
	{
		JsonObject->SetBoolField(TEXT("heuristic"), Var_Optional.bHeuristic);
	}
	if(Var_Optional.bDetection)
	{
		JsonObject->SetBoolField(TEXT("detection"), Var_Optional.bDetection);
	}
	if(Var_Optional.bPlayerReport)
	{
		JsonObject->SetBoolField(TEXT("playerreport"), Var_Optional.bPlayerReport);
	}
	if(Var_Optional.bNoReportId)
	{
		JsonObject->SetBoolField(TEXT("noreportid"), Var_Optional.bNoReportId);
	}
	if(Var_Optional.GameMode != -1)
	{
		JsonObject->SetNumberField(TEXT("gamemode"), Var_Optional.GameMode);
	}
	if(Var_Optional.SuspicionStartTime != -1)
	{
		JsonObject->SetNumberField(TEXT("suspicionstarttime"), Var_Optional.SuspicionStartTime);
	}
	if(Var_Optional.Severity != -1)
	{
		JsonObject->SetNumberField(TEXT("severity"), Var_Optional.Severity);
	}
	SendRequest(Request, JsonObject.ToSharedRef());
}
