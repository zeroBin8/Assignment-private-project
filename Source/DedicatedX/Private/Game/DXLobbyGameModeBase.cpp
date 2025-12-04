#include "Game/DXLobbyGameModeBase.h"
#include "Game/DXLobbyGameStateBase.h"
#include "Game/DXLobbyPlayerController.h"
#include "Game/DXLobbyPlayerState.h"
#include "Game/DXGameInstance.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"

ADXLobbyGameModeBase::ADXLobbyGameModeBase()
{
	bCountdownActive = false;
}

void ADXLobbyGameModeBase::CheckAllReady()
{
	if (!HasAuthority()) return;

	TArray<ADXLobbyPlayerState*> Players = GetAllMyPlayerStates();

	if (Players.Num() == 0)
	{
		CancelCountdown();
		return;
	}

	for (ADXLobbyPlayerState* LPS : Players)
	{
		if (!LPS || !LPS->bIsReady)
		{
			CancelCountdown();
			return;
		}
	}

	StartCountdown();
}

void ADXLobbyGameModeBase::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);

	if (ADXLobbyPlayerController* LPC = Cast<ADXLobbyPlayerController>(NewPlayer))
	{
		AllPlayers.Add(LPC);
	}

	FTimerHandle TimeDelay;
	GetWorld()->GetTimerManager().SetTimer(
		TimeDelay,
		this,
		&ADXLobbyGameModeBase::UpdateLobbyPlayerList,
		0.3f,
		false
	);

	CheckAllReady();
}

void ADXLobbyGameModeBase::Logout(AController* Exiting)
{
	Super::Logout(Exiting);

	if (ADXLobbyPlayerController* LPC = Cast<ADXLobbyPlayerController>(Exiting))
	{
		AllPlayers.Remove(LPC);
	}

	FTimerHandle TimeDelay;
	GetWorld()->GetTimerManager().SetTimer(
		TimeDelay,
		this,
		&ADXLobbyGameModeBase::UpdateLobbyPlayerList,
		0.3f,
		false
	);

	CheckAllReady();
}

void ADXLobbyGameModeBase::StartCountdown()
{
	if (!HasAuthority()) return;
	if (bCountdownActive) return;

	bCountdownActive = true;

	if (ADXLobbyGameStateBase* LGS = GetGameState<ADXLobbyGameStateBase>())
	{
		LGS->CountdownTime = CountdownDuration;
		LGS->bIsWaiting = false;
	}

	GetWorld()->GetTimerManager().SetTimer(
		CountdownTimerHandle,
		this,
		&ADXLobbyGameModeBase::CountdownTick,
		1.f,
		true
	);

	UE_LOG(LogTemp, Warning, TEXT("Countdown started for %d seconds"), CountdownDuration);
}

void ADXLobbyGameModeBase::CancelCountdown()
{
	if (!HasAuthority()) return;
	if (!bCountdownActive) return;

	bCountdownActive = false;
	GetWorldTimerManager().ClearTimer(CountdownTimerHandle);

	if (ADXLobbyGameStateBase* LGS = GetGameState<ADXLobbyGameStateBase>())
	{
		LGS->CountdownTime = 0.0f;
		LGS->bIsWaiting = true;
	}

	UE_LOG(LogTemp, Warning, TEXT("Countdown cancelled"));
}

void ADXLobbyGameModeBase::CountdownTick()
{
	if (!HasAuthority()) return;

	ADXLobbyGameStateBase* LGS = GetGameState<ADXLobbyGameStateBase>();

	if (!LGS)
	{
		CancelCountdown();
		return;
	}

	LGS->CountdownTime--;

	if (LGS->CountdownTime <= 0)
	{
		GetWorldTimerManager().ClearTimer(CountdownTimerHandle);

		bCountdownActive = false;
		LGS->CountdownTime = 0;

		FinishCountdown();
	}
}

void ADXLobbyGameModeBase::FinishCountdown()
{
	TArray<ADXLobbyPlayerState*> Players = GetAllMyPlayerStates();

	for (ADXLobbyPlayerState* LPS : Players)
	{
		if (!LPS || !LPS->bIsReady)
		{
			UE_LOG(LogTemp, Warning, TEXT("Countdown finished but someone unready, canceling"));
			return;
		}
	}

	if (UDXGameInstance* GI = GetGameInstance<UDXGameInstance>())
	{
		GI->AllPlayerNum = AllPlayers.Num();
		UE_LOG(LogTemp, Warning, TEXT("Saved LobbyPlayerCount = %d in GameInstance"), GI->AllPlayerNum);
	}

	StartMatchServer();
}

void ADXLobbyGameModeBase::StartMatchServer()
{
	if (!HasAuthority()) return;

	//맵 경로 확인하기
	FString MapPath = "/Game/ThirdPerson/Lvl_ThirdPerson?listen";
	UE_LOG(LogTemp, Warning, TEXT("Starting match - ServerTravel to %s"), *MapPath);

	GetWorld()->ServerTravel(MapPath);
}

TArray<ADXLobbyPlayerState*> ADXLobbyGameModeBase::GetAllMyPlayerStates() const
{
	TArray<ADXLobbyPlayerState*> Out;

	for (APlayerState* PS : GameState->PlayerArray)
	{
		if (ADXLobbyPlayerState* LPS = Cast<ADXLobbyPlayerState>(PS))
		{
			Out.Add(LPS);
		}
	}
	return Out;
}

void ADXLobbyGameModeBase::UpdateLobbyPlayerList()
{
	ADXLobbyGameStateBase* LGS = GetGameState<ADXLobbyGameStateBase>();

	LGS->UpdateLobbyList();
}
