#include "Game/DXLobbyPlayerState.h"
#include "Game/DXLobbyPlayerController.h"
#include "Game/DXLobbyGameStateBase.h"
#include "Game/DXLobbyGameModeBase.h"
#include "Net/UnrealNetwork.h"
#include "GameFramework/PlayerController.h"

ADXLobbyPlayerState::ADXLobbyPlayerState()
{
	bIsReady = false;
	bReplicates = true;
}

void ADXLobbyPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ThisClass, bIsReady);
}

void ADXLobbyPlayerState::OnRep_IsReady()
{
	ADXLobbyGameStateBase* GS = GetWorld()->GetGameState<ADXLobbyGameStateBase>();
	if (GS)
	{
		GS->OnPlayerReadyStateChanged();
	}
}

void ADXLobbyPlayerState::BeginPlay()
{
	Super::BeginPlay();

	if (HasAuthority())
	{
		if (ADXLobbyGameStateBase* GS = GetWorld()->GetGameState<ADXLobbyGameStateBase>())
		{
			GS->OnPlayerReadyStateChanged();
		}
	}
}

void ADXLobbyPlayerState::ServerRPCSetReady_Implementation(bool bReady)
{
	if (HasAuthority())
	{
		bIsReady = bReady;

		if (ADXLobbyGameModeBase* GM = GetWorld()->GetAuthGameMode<ADXLobbyGameModeBase>())
		{
			GM->CheckAllReady();
		}

		OnRep_IsReady();

		UE_LOG(LogTemp, Warning, TEXT("Name: %s - ready: %d"), *GetPlayerName(), bIsReady);
	}
}
