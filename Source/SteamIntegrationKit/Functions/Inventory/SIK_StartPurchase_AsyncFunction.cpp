// Copyright (c) 2024 Betide Studio. All Rights Reserved.


#include "SIK_StartPurchase_AsyncFunction.h"

#include "Async/Async.h"

USIK_StartPurchase_AsyncFunction* USIK_StartPurchase_AsyncFunction::StartPurchase(TArray<FSIK_SteamItemDef> Items,
                                                                                  TArray<int32> Quantity)
{
	USIK_StartPurchase_AsyncFunction* Node = NewObject<USIK_StartPurchase_AsyncFunction>();
	Node->Items = Items;
	Node->Quantity = Quantity;
	return Node;
}

#if (WITH_ENGINE_STEAM && ONLINESUBSYSTEMSTEAM_PACKAGE) || (WITH_STEAMKIT && !WITH_ENGINE_STEAM)
void USIK_StartPurchase_AsyncFunction::OnStartPurchaseResult(SteamInventoryStartPurchaseResult_t* SteamInventoryStartPurchaseResult, bool bIOFailure)
{
	auto Param = *SteamInventoryStartPurchaseResult;
	AsyncTask(ENamedThreads::GameThread, [this, Param, bIOFailure]()
	{
		if(bIOFailure)
		{
			OnFailure.Broadcast(ESIK_Result::ResultFail, 0, 0);
		}
		else
		{
			TEnumAsByte<ESIK_Result> Result = static_cast<ESIK_Result>(Param.m_result);
			OnSuccess.Broadcast(Result, Param.m_ulOrderID, Param.m_ulTransID);
		}
	});
	SetReadyToDestroy();
	MarkAsGarbage();
}
#endif

void USIK_StartPurchase_AsyncFunction::Activate()
{
	Super::Activate();
#if (WITH_ENGINE_STEAM && ONLINESUBSYSTEMSTEAM_PACKAGE) || (WITH_STEAMKIT && !WITH_ENGINE_STEAM)
	if(!SteamInventory())
	{
		OnFailure.Broadcast(ESIK_Result::ResultFail, 0, 0);
		SetReadyToDestroy();
		MarkAsGarbage();
		return;
	}
	if(Items.Num() == 0 || Items.Num() != Quantity.Num())
	{
		OnFailure.Broadcast(ESIK_Result::ResultInvalidParam, 0, 0);
		SetReadyToDestroy();
		MarkAsGarbage();
		return;
	}
	TArray<SteamItemDef_t> ItemDefs;
	TArray<uint32> Quantities;
	for(int i = 0; i < Items.Num(); i++)
	{
		ItemDefs.Add(Items[i].GetSteamItemDef());
		Quantities.Add(Quantity[i]);
	}
	CallbackHandle = SteamInventory()->StartPurchase(ItemDefs.GetData(), Quantities.GetData(), ItemDefs.Num());
	if(CallbackHandle == k_uAPICallInvalid)
	{
		OnFailure.Broadcast(ESIK_Result::ResultFail, 0, 0);
		SetReadyToDestroy();
		MarkAsGarbage();
		return;
	}
	CallResult.Set(CallbackHandle, this, &USIK_StartPurchase_AsyncFunction::OnStartPurchaseResult);
#else
	OnFailure.Broadcast(ESIK_Result::ResultFail, 0, 0);
	SetReadyToDestroy();
	MarkAsGarbage();
#endif
}
