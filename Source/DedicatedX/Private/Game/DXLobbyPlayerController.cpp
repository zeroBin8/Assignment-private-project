#include "Game/DXLobbyPlayerController.h"
#include "Game/DXLobbyPlayerState.h"
#include "Blueprint/UserWidget.h"
#include "UI/LobbyUI.h"
#include "UI/LobbyPlayerList.h"
#include "GameFramework/PlayerState.h"

void ADXLobbyPlayerController::BeginPlay()
{
	Super::BeginPlay();

    bShowMouseCursor = true;

    FInputModeUIOnly InputMode;
    SetInputMode(InputMode);

    if (IsLocalController())
    {
        if (IsValid(LobbyWidgetClass))
        {
            LobbyWidget = CreateWidget<ULobbyUI>(this, LobbyWidgetClass);
            LobbyWidget->AddToViewport();

            ClientRPCRefreshLobbyPlayerList();
        }

    }
}

void ADXLobbyPlayerController::UpdateStartTimer(int32 Time)
{
    if (IsValid(LobbyWidget))
    {
        LobbyWidget->SetTimerText(Time);
    }
}

void ADXLobbyPlayerController::WaitingTimerText()
{
    if (IsValid(LobbyWidget))
    {
        LobbyWidget->ResetTimerText();
    }
}

void ADXLobbyPlayerController::ClientRPCRefreshLobbyPlayerList_Implementation()
{
    if (IsValid(LobbyWidget) && IsLocalController())
    {
        LobbyWidget->UpdatePlayerList();
    }
}

void ADXLobbyPlayerController::ServerRPCToggleReady_Implementation()
{
    ADXLobbyPlayerState* LPS = GetPlayerState<ADXLobbyPlayerState>();
    if (LPS)
    {
        bool NewReady = !LPS->bIsReady;
        LPS->ServerRPCSetReady(NewReady); // PlayerState RPC »£√‚
    }
}
