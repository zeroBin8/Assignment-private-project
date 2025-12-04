#include "Game/DXLobbyGameStateBase.h"
#include "Game/DXLobbyPlayerState.h"
#include "Game/DXGameInstance.h"
#include "Game/DXLobbyPlayerController.h"
#include "Net/UnrealNetwork.h"
#include "GameFramework/PlayerState.h"

ADXLobbyGameStateBase::ADXLobbyGameStateBase()
{
	CountdownTime = 0.0f;
	bReplicates = true;
}

void ADXLobbyGameStateBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ThisClass, CountdownTime);
}

void ADXLobbyGameStateBase::OnPlayerReadyStateChanged()
{
	OnLobbyListUpdated.Broadcast();
}

void ADXLobbyGameStateBase::UpdateLobbyList()
{
	AllPlayerStates.Empty();

	for (APlayerState* PS : PlayerArray)
	{
		if (ADXLobbyPlayerState* LPS = Cast<ADXLobbyPlayerState>(PS))
		{
			AllPlayerStates.Add(LPS);
		}
	}
}

void ADXLobbyGameStateBase::OnRep_AllPlayerStates()
{
	OnLobbyListUpdated.Broadcast();
}

void ADXLobbyGameStateBase::OnRep_CountdownTime()
{
	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (!PC) return;

	ADXLobbyPlayerController* LPC = Cast<ADXLobbyPlayerController>(PC);
	if (!LPC) return;

	LPC->UpdateStartTimer(CountdownTime);
}

void ADXLobbyGameStateBase::OnRep_CountdownState()
{
	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (!PC) return;

	ADXLobbyPlayerController* LPC = Cast<ADXLobbyPlayerController>(PC);
	if (!LPC) return;

	if (bIsWaiting)
	{
		LPC->WaitingTimerText();
	}
	else
	{
		LPC->UpdateStartTimer(CountdownTime);
	}
}
