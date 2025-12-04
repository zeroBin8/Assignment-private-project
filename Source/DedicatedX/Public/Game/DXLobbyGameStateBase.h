#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "DXLobbyGameStateBase.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnLobbyListUpdated);

class ADXLobbyPlayerState;

UCLASS()
class DEDICATEDX_API ADXLobbyGameStateBase : public AGameStateBase
{
	GENERATED_BODY()

public:
	ADXLobbyGameStateBase();

	UPROPERTY(ReplicatedUsing = OnRep_CountdownTime)
	float CountdownTime;

	UPROPERTY(ReplicatedUsing = OnRep_CountdownState)
	bool bIsWaiting = true;

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION()
	void OnPlayerReadyStateChanged();

	UPROPERTY()
	FOnLobbyListUpdated OnLobbyListUpdated;

	void UpdateLobbyList();

	UPROPERTY(ReplicatedUsing = OnRep_AllPlayerStates)
	TArray<ADXLobbyPlayerState*> AllPlayerStates;

	UFUNCTION()
	void OnRep_AllPlayerStates();
protected:
	UFUNCTION()
	void OnRep_CountdownTime();

	UFUNCTION()
	void OnRep_CountdownState();
	
};
