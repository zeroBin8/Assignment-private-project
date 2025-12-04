#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "DXPlayerController.generated.h"

class UUserWidget;
class UGameResult;
class UPoliceBlind;
class UPlayerUI;
class UPoliceUI;
class UGameResult;

UCLASS()
class DEDICATEDX_API ADXPlayerController : public APlayerController
{
	GENERATED_BODY()
	
#pragma region ADXPlayerController Override

public:
	virtual void BeginPlay() override;

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

#pragma endregion

public:
	UPROPERTY(Replicated, EditAnywhere, BlueprintReadWrite)
	FText NotificationText;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSubclassOf<UUserWidget> NotificationTextUIClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSubclassOf<UGameResult> GameResultUIClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSubclassOf<UPlayerUI> PlayerUIClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSubclassOf<UPoliceUI> PoliceUIClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSubclassOf<UPoliceBlind> PoliceBlindUIClass;

	TObjectPtr<UPoliceBlind> PoliceBlind;
	TObjectPtr<UPoliceUI> PoliceUI;
	TObjectPtr<UPlayerUI> PlayerUI;

	TObjectPtr<UGameResult> GameResultUIRef;

	int32 BlindTime = 5;

	FTimerHandle PoliceBlindTimer;

public:
	void OnCharacterDead();

	UFUNCTION(Client, Reliable)
	void ClientRPCShowGameResultWidget(int32 InRanking);

	UFUNCTION(Client, Reliable)
	void ClientRPCClearResultWidget();

	UFUNCTION(Client, Reliable)
	void ClientRPCReturnToTitle();

	UFUNCTION(Client, Reliable)
	void ClientRPCUpdateGameTime(float TimeRemaining);

	UFUNCTION(Client, Reliable)
	void ClientRPCShowRoleUI(bool bIsPolice);

	void ShowPoliceStartUI();

	void ShowPoliceUI();

	void ShowThiefUI();

	void UpdateCountDownText();

	void StartCountdownTimer();

	void UpdatePoliceLifeText(int32 Life);

	void CountDown();
};
