#include "UI/LobbyPlayerList.h"
#include "Components/TextBlock.h"

void ULobbyPlayerList::SetPlayerListName(const FString& InName)
{
    if (IsValid(TextBlock_PlayerName))
    {
        TextBlock_PlayerName->SetText(FText::FromString(InName));
    }
}

void ULobbyPlayerList::SetReady(bool bReady)
{
    if (IsValid(TextBlock_Ready))
    {
        if (bReady)
        {
            TextBlock_Ready->SetText(FText::FromString("Ready"));
        }
        else
        {
            TextBlock_Ready->SetText(FText::FromString("Not Ready"));
        }

        FSlateColor ReadyColor = FSlateColor(FLinearColor(0.1f, 1.0f, 0.1f));      // 초록색
        FSlateColor NotReadyColor = FSlateColor(FLinearColor(1.0f, 0.1f, 0.1f));   // 빨강색

        TextBlock_Ready->SetColorAndOpacity(bReady ? ReadyColor : NotReadyColor);
    }
}
