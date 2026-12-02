#include "SummonArena/Profile/SAProfileStorage.h"
#include "SummonArena/Profile/SASaveGame.h"
#include "SummonArena/Core/SALog.h"
#include "Kismet/GameplayStatics.h"

void USASaveGameStorage::Configure(const FString& InSlotName, int32 InUserIndex)
{
	SlotName = InSlotName.IsEmpty() ? TEXT("SummonArena") : InSlotName;
	UserIndex = InUserIndex;
}

bool USASaveGameStorage::HasSavedProfile() const
{
	return UGameplayStatics::DoesSaveGameExist(SlotName, UserIndex);
}

bool USASaveGameStorage::SaveProfile(const FSAProfileData& Data)
{
	USASaveGame* SaveObject = Cast<USASaveGame>(UGameplayStatics::CreateSaveGameObject(USASaveGame::StaticClass()));
	if (!SaveObject)
	{
		return false;
	}
	SaveObject->Data = Data;
	const bool bSaved = UGameplayStatics::SaveGameToSlot(SaveObject, SlotName, UserIndex);
	if (!bSaved)
	{
		UE_LOG(LogSummonArena, Warning, TEXT("SaveGameToSlot failed: %s"), *SlotName);
	}
	return bSaved;
}

bool USASaveGameStorage::LoadProfile(FSAProfileData& OutData)
{
	if (!HasSavedProfile())
	{
		return false;
	}
	const USASaveGame* SaveObject = Cast<USASaveGame>(UGameplayStatics::LoadGameFromSlot(SlotName, UserIndex));
	if (!SaveObject)
	{
		UE_LOG(LogSummonArena, Warning, TEXT("Save slot '%s' exists but could not be read."), *SlotName);
		return false;
	}
	OutData = SaveObject->Data;
	return true;
}

bool USASaveGameStorage::DeleteProfile()
{
	return !HasSavedProfile() || UGameplayStatics::DeleteGameInSlot(SlotName, UserIndex);
}
