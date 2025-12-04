#include "Player/DXPlayerController.h"
#include "DedicatedX/DedicatedX.h"
#include "Game/DXGameModeBase.h"
#include "UI/GameResult.h"
#include "UI/PlayerUI.h"
#include "UI/PoliceBlind.h"
#include "UI/PoliceUI.h"

#include "Blueprint/UserWidget.h"
#include "Net/UnrealNetwork.h"
#include "Kismet/GameplayStatics.h"
#include "Components/TextBlock.h"

void ADXPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (IsLocalController() == false)
	{
		return;
	}

	FInputModeGameOnly Mode;
	SetInputMode(Mode);

	bShowMouseCursor = false;

	if (IsValid(NotificationTextUIClass))
	{
		UUserWidget* NotificationTextUI = CreateWidget<UUserWidget>(this, NotificationTextUIClass);

		if (IsValid(NotificationTextUI))
		{
			NotificationTextUI->AddToViewport(1);

			NotificationTextUI->SetVisibility(ESlateVisibility::Visible);
		}
	}
}

void ADXPlayerController::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ThisClass, NotificationText);
}

void ADXPlayerController::OnCharacterDead()
{
	ADXGameModeBase* GameMode = Cast<ADXGameModeBase>(UGameplayStatics::GetGameMode(this));

	if (HasAuthority() && IsValid(GameMode))
	{
		GameMode->OnCharacterDead(this);
	}
}

void ADXPlayerController::ClientRPCClearResultWidget_Implementation()
{
	if (IsLocalController())
	{
		if (IsValid(GameResultUIRef))
		{
			GameResultUIRef->RemoveFromParent();
			GameResultUIRef = nullptr;
		}
	}
}

void ADXPlayerController::ClientRPCUpdateGameTime_Implementation(float TimeRemaining)
{
	if (IsValid(PoliceUI))
	{
		PoliceUI->SetPoliceTimerText(TimeRemaining);
	}

	if (IsValid(PlayerUI))
	{
		PlayerUI->SetPlayerTimerText(TimeRemaining);
	}
}

void ADXPlayerController::ClientRPCShowRoleUI_Implementation(bool bIsPolice)
{
	if (bIsPolice)
	{
		ShowPoliceStartUI();
	}
	else
	{
		ShowThiefUI();
	}
}

void ADXPlayerController::ShowPoliceStartUI()
{
	if (IsLocalController() == false)
	{
		return;
	}

	if (IsValid(PoliceBlindUIClass))
	{
		PoliceBlind = CreateWidget<UPoliceBlind>(this, PoliceBlindUIClass);

		PoliceBlind->AddToViewport();

		FInputModeUIOnly Mode;
		SetInputMode(Mode);
	}

	BlindTime = 5;

	UpdateCountDownText();
	StartCountdownTimer();
}

void ADXPlayerController::ShowPoliceUI()
{
	if (IsLocalController() == false)
	{
		return;
	}
	
	if (IsValid(PoliceBlind))
	{
		PoliceBlind->RemoveFromParent();
	}

	if (IsValid(PoliceUIClass))
	{
		PoliceUI = CreateWidget<UPoliceUI>(this, PoliceUIClass);
		PoliceUI->AddToViewport(1);

		FInputModeGameOnly Mode;
		SetInputMode(Mode);
	}
}

void ADXPlayerController::ShowThiefUI()
{
	if (IsLocalController() == false)
	{
		return;
	}
	
	if (IsValid(PlayerUIClass))
	{
		UE_LOG(LogTemp, Warning, TEXT("Theif UI"));
		PlayerUI = CreateWidget<UPlayerUI>(this, PlayerUIClass);
		PlayerUI->AddToViewport();
	}
}

void ADXPlayerController::UpdateCountDownText()
{
	if (IsValid(PoliceBlind))
	{
		PoliceBlind->SetCount(BlindTime);
	}
}

void ADXPlayerController::StartCountdownTimer()
{
	GetWorld()->GetTimerManager().SetTimer(
		PoliceBlindTimer,
		this,
		&ThisClass::CountDown,
		1.f,
		true
	);
}

void ADXPlayerController::UpdatePoliceLifeText(int32 Life)
{
	if (IsValid(PoliceUI))
	{
		PoliceUI->SetPlayerLifeText(Life);
	}
}

void ADXPlayerController::CountDown()
{
	BlindTime--;

	UpdateCountDownText();

	if (BlindTime <= 0)
	{
		GetWorld()->GetTimerManager().ClearTimer(PoliceBlindTimer);
		ShowPoliceUI();
	}
}

void ADXPlayerController::ClientRPCReturnToTitle_Implementation()
{
	if (IsLocalController() == true)
	{ // 서버의 레벨이 변경되는걸 원치 않음. 클라이언트가 이동해야하므로 if() 처리.
		UGameplayStatics::OpenLevel(GetWorld(), FName(TEXT("Title")), true);
	}
}

void ADXPlayerController::ClientRPCShowGameResultWidget_Implementation(int32 InRanking)
{
	if (IsLocalController())
	{
		if (IsValid(GameResultUIClass))
		{
			GameResultUIRef = CreateWidget<UGameResult>(this, GameResultUIClass);

			if (IsValid(GameResultUIRef))
			{
				GameResultUIRef->AddToViewport(3);

				FString GameResultString = FString::Printf(TEXT("%s"), InRanking == 1 ? TEXT("Winner Winner!") : TEXT("Looser..."));
				GameResultUIRef->ResultText->SetText(FText::FromString(GameResultString));

				//FString RankingString = FString::Printf(TEXT("#%02d"), InRanking);
				GameResultUIRef->RankingText->SetText(FText::FromString(""));

				FInputModeUIOnly Mode;
				Mode.SetWidgetToFocus(GameResultUIRef->GetCachedWidget());
				SetInputMode(Mode);

				bShowMouseCursor = true;
			}
		}
	}
}
