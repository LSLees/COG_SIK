// Copyright (c) 2024 Betide Studio. All Rights Reserved.


#include "SIK_BaseWebApi.h"
#include "GenericPlatform/GenericPlatformHttp.h"
#include "Policies/CondensedJsonPrintPolicy.h"

namespace SIKWebApi
{
	using FCondensedWriter = TJsonWriter<TCHAR, TCondensedJsonPrintPolicy<TCHAR>>;
	using FCondensedWriterFactory = TJsonWriterFactory<TCHAR, TCondensedJsonPrintPolicy<TCHAR>>;

	static FString ObjectToJson(const TSharedRef<FJsonObject>& Object)
	{
		FString Json;
		TSharedRef<FCondensedWriter> Writer = FCondensedWriterFactory::Create(&Json);
		FJsonSerializer::Serialize(Object, Writer);
		return Json;
	}

	/** Converts a value to the text used when it is sent as a plain name=value parameter. */
	static FString ValueToParameter(const TSharedPtr<FJsonValue>& Value)
	{
		switch (Value->Type)
		{
		case EJson::String:
			return Value->AsString();
		case EJson::Number:
			return FString::SanitizeFloat(Value->AsNumber(), 0);
		case EJson::Boolean:
			return Value->AsBool() ? TEXT("1") : TEXT("0");
		case EJson::Array:
			{
				FString Json;
				TSharedRef<FCondensedWriter> Writer = FCondensedWriterFactory::Create(&Json);
				FJsonSerializer::Serialize(Value->AsArray(), Writer);
				return Json;
			}
		case EJson::Object:
			return ObjectToJson(Value->AsObject().ToSharedRef());
		default:
			return FString();
		}
	}
}

void USIK_BaseWebApi::SendRequest(const TSharedRef<IHttpRequest>& Request, const TSharedRef<FJsonObject>& Params)
{
	const FString URL = Request->GetURL();
	const TSharedRef<FJsonObject> Payload = MakeShared<FJsonObject>();
	FString CallerJson;
	bool bHasIndexedName = false;

	TArray<FString> Arguments;
	auto AddArgument = [&Arguments](const FString& Name, const FString& Value)
	{
		Arguments.Add(FGenericPlatformHttp::UrlEncode(Name) + TEXT("=") + FGenericPlatformHttp::UrlEncode(Value));
	};

	for (const auto& Field : Params->Values)
	{
		if (!Field.Value.IsValid())
		{
			continue;
		}
		const FString Name(*Field.Key);
		if (Name == TEXT("key") || Name == TEXT("format"))
		{
			// Steam wants these as separate parameters, even next to input_json.
			AddArgument(Name, SIKWebApi::ValueToParameter(Field.Value));
		}
		else if (Name == TEXT("input_json"))
		{
			CallerJson = SIKWebApi::ValueToParameter(Field.Value);
		}
		else
		{
			Payload->Values.Add(Field.Key, Field.Value);
			bHasIndexedName |= Name.EndsWith(TEXT("]"));
		}
	}

	if (!CallerJson.IsEmpty())
	{
		// JSON supplied by the caller is merged in. Numbers stay as text so that 64-bit IDs keep every digit.
		TSharedPtr<FJsonObject> CallerObject;
		TSharedRef<TJsonReader<TCHAR>> Reader = TJsonReaderFactory<TCHAR>::Create(CallerJson);
		if (FJsonSerializer::Deserialize(Reader, CallerObject, FJsonSerializer::EFlags::StoreNumbersAsStrings) && CallerObject.IsValid())
		{
			for (const auto& Field : CallerObject->Values)
			{
				Payload->Values.Add(Field.Key, Field.Value);
			}
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("Steam Web API: ignoring the Input Json value because it is not a valid JSON object"));
		}
	}

	// Array items named like itemdefid[0] are only understood as plain parameters, not inside input_json.
	if (URL.Contains(TEXT("Service/")) && !bHasIndexedName)
	{
		AddArgument(TEXT("input_json"), SIKWebApi::ObjectToJson(Payload));
	}
	else
	{
		for (const auto& Field : Payload->Values)
		{
			if (Field.Value.IsValid())
			{
				AddArgument(FString(*Field.Key), SIKWebApi::ValueToParameter(Field.Value));
			}
		}
	}

	const FString Encoded = FString::Join(Arguments, TEXT("&"));
	if (Request->GetVerb() == TEXT("GET"))
	{
		Request->SetURL(URL + TEXT("?") + Encoded);
	}
	else
	{
		Request->SetContentAsString(Encoded);
	}
	Request->OnProcessRequestComplete().BindUObject(this, &USIK_BaseWebApi::OnResponseReceived);
	Request->ProcessRequest();
}

void USIK_BaseWebApi::OnResponseReceived(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful)
{
	if(!bWasSuccessful)
	{
		OnResponse.Broadcast(false, FSIK_BaseWebApiResponse(-1, "Request failed"));
		DestroyAsyncTask();
		return;
	}
	if(!Response.IsValid())
	{
		OnResponse.Broadcast(false, FSIK_BaseWebApiResponse(-1, "Response is invalid"));
		DestroyAsyncTask();
		return;
	}
	OnResponse.Broadcast(true, FSIK_BaseWebApiResponse(Response->GetResponseCode(), Response->GetContentAsString()));
	DestroyAsyncTask();
}

void USIK_BaseWebApi::DestroyAsyncTask()
{
	SetReadyToDestroy();
#if ENGINE_MAJOR_VERSION == 5
	MarkAsGarbage();
#else
	MarkPendingKill();
#endif
}