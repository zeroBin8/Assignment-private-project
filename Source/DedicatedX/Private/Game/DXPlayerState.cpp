#include "Game/DXPlayerState.h"
#include "Player/DXPlayerController.h"
#include "Net/UnrealNetwork.h"

void ADXPlayerState::OnRep_Role()
{
	/*APlayerController* PC = Cast<APlayerController>(GetPawn() ? GetPawn()->GetController() : nullptr);
	if (!PC) return;

	ADXPlayerController* DXPC = Cast<ADXPlayerController>(PC);
	if (!DXPC) return;
	
	if (bIsPolice)
	{
		UE_LOG(LogTemp, Warning, TEXT("Police UI"));
		DXPC->ShowPoliceStartUI();
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Theif UI"));
		DXPC->ShowThiefUI();
	}*/
}

void ADXPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ThisClass, bIsPolice)
}
