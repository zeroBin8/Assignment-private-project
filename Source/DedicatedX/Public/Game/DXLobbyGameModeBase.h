#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "DXLobbyGameModeBase.generated.h"

class ADXLobbyPlayerState;
class ADXLobbyPlayerController;

UCLASS()
class DEDICATEDX_API ADXLobbyGameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:
	ADXLobbyGameModeBase();

	void CheckAllReady();

	int32 CountdownDuration = 5;

protected:
	virtual void PostLogin(APlayerController* NewPlayer) override;
	virtual void Logout(AController* Exiting) override;

	FTimerHandle CountdownTimerHandle;
	bool bCountdownActive;
	
	void StartCountdown();
	void CancelCountdown();
	void CountdownTick();
	void FinishCountdown();

	void StartMatchServer();

	TArray<ADXLobbyPlayerState*> GetAllMyPlayerStates() const;

	TArray<ADXLobbyPlayerController*> AllPlayers;

	void UpdateLobbyPlayerList();
};
