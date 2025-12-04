#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "DXLobbyPlayerController.generated.h"

class ULobbyUI;
class ULobbyPlayerList;

UCLASS()
class DEDICATEDX_API ADXLobbyPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<ULobbyUI> LobbyWidgetClass;

	TObjectPtr<ULobbyUI> LobbyWidget;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<ULobbyPlayerList> LobbyPlayerListClass;

	UFUNCTION(Server, Reliable)
	void ServerRPCToggleReady();

	UFUNCTION(Client, Reliable)
	void ClientRPCRefreshLobbyPlayerList();

	void UpdateStartTimer(int32 Time);

	void WaitingTimerText();
};
