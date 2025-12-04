#include "Game/DXGameModeBase.h"
#include "Game/DXGameStateBase.h"
#include "Game/DXGameInstance.h"
#include "DedicatedX/DedicatedX.h"
#include "Player/DXPlayerController.h"
#include "Player/DXCharacter.h"
#include "Game/DXPlayerState.h"
#include "Kismet/GameplayStatics.h"

void ADXGameModeBase::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);

	ADXPlayerController* NewPlayerController = Cast<ADXPlayerController>(NewPlayer);
	if (IsValid(NewPlayerController) == true)
	{
		AlivePlayerControllers.Add(NewPlayerController);

		NewPlayerController->NotificationText = FText::FromString(TEXT("Connected to the game server."));
	}
}

void ADXGameModeBase::Logout(AController* Exiting)
{
	Super::Logout(Exiting);

	ADXPlayerController* ExitingPlayerController = Cast<ADXPlayerController>(Exiting);
	if (IsValid(ExitingPlayerController) == true && AlivePlayerControllers.Find(ExitingPlayerController) != INDEX_NONE)
	{
		AlivePlayerControllers.Remove(ExitingPlayerController);
		DeadPlayerControllers.Add(ExitingPlayerController);
	}
}

void ADXGameModeBase::BeginPlay()
{
	Super::BeginPlay();

	GetWorld()->GetTimerManager().SetTimer(
		MainTimerHandle,
		this,
		&ThisClass::OnMainTimerElapsed,
		1.f,
		true
	);

	RemainWaitingTimeForPlaying = WaitingTime;
	RemainWaitingTimeForEnding = EndingTime;

	if (UDXGameInstance* GI = GetGameInstance<UDXGameInstance>())
	{
		MinimumPlayerCountForPlaying = GI->AllPlayerNum;
	}
}

void ADXGameModeBase::OnMainTimerElapsed()
{
	ADXGameStateBase* DXGameState = GetGameState<ADXGameStateBase>();
	if (IsValid(DXGameState) == false)
	{
		return;
	}

	switch (DXGameState->MatchState)
	{
	case EMatchState::None:
		break;
	case EMatchState::Waiting:
	{
		FString NotificationString = FString::Printf(TEXT(""));

		if (AlivePlayerControllers.Num() < MinimumPlayerCountForPlaying)
		{
			NotificationString = FString::Printf(TEXT("Wait another players for playing."));

			RemainWaitingTimeForPlaying = WaitingTime;
		}
		else
		{
			NotificationString = FString::Printf(TEXT("Wait %d seconds for playing."), RemainWaitingTimeForPlaying);

			--RemainWaitingTimeForPlaying;
		}

		if (RemainWaitingTimeForPlaying <= 0)
		{
			NotificationString = FString::Printf(TEXT(""));

			AssignRoles();
			DXGameState->MatchState = EMatchState::Playing;

			StartGameTimer(RemainingGameTime);
		}

		NotifyToAllPlayer(NotificationString);

		break;
	}
	case EMatchState::Playing:
	{
		DXGameState->TheifPlayerControllerCount = TheifPlayerControllers.Num();

		FString NotificationString = FString::Printf(TEXT("%d / %d"), DXGameState->TheifPlayerControllerCount, DXGameState->TheifPlayerControllerCount + DeadPlayerControllers.Num());

		NotifyToAllPlayer(NotificationString);

		if (DXGameState->TheifPlayerControllerCount == 0)
		{
			DXGameState->MatchState = EMatchState::Ending;

			/*for (int32 i = 0; i < DeadPlayerControllers.Num(); ++i)
			{
				DeadPlayerControllers[i]->ClientRPCShowGameResultWidget(0);
			}*/
			GetWorld()->GetTimerManager().ClearTimer(GameTimerHandle);
			AlivePlayerControllers[0]->ClientRPCShowGameResultWidget(1); // Police WIn
		}

		break;
	}
	case EMatchState::Ending:
	{
		FString NotificationString = FString::Printf(TEXT("Waiting %d for returning to title."), RemainWaitingTimeForEnding);

		NotifyToAllPlayer(NotificationString);

		--RemainWaitingTimeForEnding;

		if (RemainWaitingTimeForEnding <= 0)
		{
			for (auto AliveController : AlivePlayerControllers)
			{
				AliveController->ClientRPCReturnToTitle();
			}
			for (auto DeadController : DeadPlayerControllers)
			{
				DeadController->ClientRPCReturnToTitle();
			}

			MainTimerHandle.Invalidate();
			GetWorld()->GetTimerManager().ClearTimer(GameTimerHandle);

			FName CurrentLevelName = FName(UGameplayStatics::GetCurrentLevelName(this));
			UGameplayStatics::OpenLevel(this, CurrentLevelName, true, FString(TEXT("listen")));

			return;
		}

		break;
	}
		break;
	case EMatchState::End:
		break;
	default:
		break;
	}
}

void ADXGameModeBase::NotifyToAllPlayer(const FString& NotificationString)
{
	for (auto AlivePlayerController : AlivePlayerControllers)
	{
		AlivePlayerController->NotificationText = FText::FromString(NotificationString);
	}

	for (auto DeadPlayerController : DeadPlayerControllers)
	{
		DeadPlayerController->NotificationText = FText::FromString(NotificationString);
	}
}

void ADXGameModeBase::OnCharacterDead(ADXPlayerController* InController)
{
	if (!IsValid(InController) || AlivePlayerControllers.Find(InController) == INDEX_NONE)
	{
		return;
	}

	ADXPlayerState* PS = InController->GetPlayerState<ADXPlayerState>();
	
	if (!PS->bIsPolice) // Theif
	{
		InController->ClientRPCShowGameResultWidget(0);

		TheifPlayerControllers.Remove(InController);
		AlivePlayerControllers.Remove(InController);
		DeadPlayerControllers.Add(InController);
	}
	else
	{
		ADXGameStateBase* DXGameState = GetGameState<ADXGameStateBase>();

		DXGameState->MatchState = EMatchState::Ending;

		InController->ClientRPCShowGameResultWidget(0); //Police Loose
		DeadPlayerControllers.Add(InController);

		UE_LOG(LogTemp, Warning, TEXT("timer clear"));
		GetWorld()->GetTimerManager().ClearTimer(GameTimerHandle);

	}

}

void ADXGameModeBase::AssignRoles()
{
	int32 Count = AlivePlayerControllers.Num();

	if (Count == 0) return;

	int32 RandomIndex = FMath::RandRange(0, Count - 1);

	for (int32 i = 0; i < Count; ++i)
	{
		ADXPlayerController* PC = AlivePlayerControllers[i];
		ADXPlayerState* PS = PC->GetPlayerState<ADXPlayerState>();

		bool bPolice = (i == RandomIndex);

		PS->bIsPolice = bPolice;

		if (!bPolice)
		{
			TheifPlayerControllers.Add(PC);
		}
		
		ADXCharacter* Character = Cast<ADXCharacter>(PC->GetPawn());
		if (Character)
		{
			Character->InitRoleLife(bPolice);

			UE_LOG(LogTemp, Warning, TEXT("%s assigned as %s with Life: %d"),
				*PC->GetName(),
				bPolice ? TEXT("Police") : TEXT("Thief"),
				Character->Life);
		}

		PC->ClientRPCShowRoleUI(bPolice);
	}
}

void ADXGameModeBase::StartGameTimer(float Duration)
{
	RemainingGameTime = Duration;

	GetWorld()->GetTimerManager().SetTimer(
		GameTimerHandle,
		this,
		&ThisClass::OnGameTimerTick,
		1.f,
		true
	);
}

void ADXGameModeBase::OnGameTimerTick()
{
	RemainingGameTime--;

	for (auto PC : AlivePlayerControllers)
	{
		PC->ClientRPCUpdateGameTime(RemainingGameTime);
	}

	// 시간 종료 시 게임 종료 처리
	if (RemainingGameTime <= 0)
	{
		GetWorld()->GetTimerManager().ClearTimer(GameTimerHandle);
		ADXGameStateBase* DXGameState = GetGameState<ADXGameStateBase>();

		for (int32 i = 0; i < TheifPlayerControllers.Num(); ++i)
		{
			TheifPlayerControllers[i]->ClientRPCClearResultWidget();
			TheifPlayerControllers[i]->ClientRPCShowGameResultWidget(1);
		}

		for (int32 i = 0; i < DeadPlayerControllers.Num(); ++i)
		{
			DeadPlayerControllers[i]->ClientRPCClearResultWidget();
			DeadPlayerControllers[i]->ClientRPCShowGameResultWidget(1);
		}

		for (int32 i = 0; i < AlivePlayerControllers.Num(); ++i)
		{
			ADXPlayerState* PS = AlivePlayerControllers[i]->GetPlayerState<ADXPlayerState>();
			if (!PS->bIsPolice) continue;

			AlivePlayerControllers[i]->ClientRPCClearResultWidget();
			AlivePlayerControllers[i]->ClientRPCShowGameResultWidget(0);
		}

		DXGameState->MatchState = EMatchState::Ending;
	}
}
