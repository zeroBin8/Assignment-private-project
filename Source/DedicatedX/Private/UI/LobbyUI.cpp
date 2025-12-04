#include "UI/LobbyUI.h"
#include "UI/LobbyPlayerList.h"
#include "Components/Button.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Components/TextBlock.h"
#include "Game/DXLobbyGameStateBase.h"
#include "Game/DXLobbyPlayerState.h"
#include "Game/DXLobbyPlayerController.h"

void ULobbyUI::NativeConstruct()
{
	Super::NativeConstruct();

    if (Button_Ready)
    {
        Button_Ready->OnClicked.AddDynamic(this, &ULobbyUI::OnReadyButtonClicked);
    }

    if (ADXLobbyGameStateBase* GS = GetWorld()->GetGameState<ADXLobbyGameStateBase>())
    {
        GS->OnLobbyListUpdated.AddDynamic(this, &ULobbyUI::UpdatePlayerList);

        GetWorld()->GetTimerManager().SetTimerForNextTick([this, GS]()
            {
                UpdatePlayerList();
            });
    }
}

void ULobbyUI::UpdatePlayerList()
{
    if (!VerticalBox_PlayerList || !PlayerListEntryClass) return;

    VerticalBox_PlayerList->ClearChildren();

    ADXLobbyGameStateBase* GS = GetWorld()->GetGameState<ADXLobbyGameStateBase>();
    if (!GS) return;

   
    for (APlayerState* PS : GS->PlayerArray)
    {
        if (ADXLobbyPlayerState* LPS = Cast<ADXLobbyPlayerState>(PS))
        {
            ULobbyPlayerList* Entry = CreateWidget<ULobbyPlayerList>(GetWorld(), PlayerListEntryClass);
            if (Entry)
            {
                Entry->SetPlayerListName(LPS->GetPlayerName());
                Entry->SetReady(LPS->bIsReady);

                VerticalBox_PlayerList->AddChildToVerticalBox(Entry);
            }
        }
    }
}

void ULobbyUI::OnReadyButtonClicked()
{
    ADXLobbyPlayerController* PC = Cast<ADXLobbyPlayerController>(GetOwningPlayer());
    if (!PC) return;

    PC->ServerRPCToggleReady();
}

void ULobbyUI::SetTimerText(int32 Time)
{
    if (IsValid(TextBlock_StartTimer))
    {
        FString TimeText = FString::Printf(TEXT("Start in %d s"), Time);
        TextBlock_StartTimer->SetText(FText::FromString(TimeText));
    }
}

void ULobbyUI::ResetTimerText()
{
    if (IsValid(TextBlock_StartTimer))
    {
        TextBlock_StartTimer->SetText(FText::FromString("Wait for Player..."));
    }
}
