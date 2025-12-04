#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "DXLobbyPlayerState.generated.h"


UCLASS()
class DEDICATEDX_API ADXLobbyPlayerState : public APlayerState
{
	GENERATED_BODY()
public:
	ADXLobbyPlayerState();

	UPROPERTY(ReplicatedUsing = OnRep_IsReady)
	bool bIsReady;

	UFUNCTION(Server, Reliable)
	void ServerRPCSetReady(bool bReady);

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

protected:
	UFUNCTION()
	void OnRep_IsReady();

	virtual void BeginPlay() override;
	
};
