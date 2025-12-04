#include "UI/PlayerUI.h"
#include "Components/TextBlock.h"

void UPlayerUI::SetPlayerTimerText(int32 TIme)
{
	if (IsValid(Text_Timer))
	{
		int32 Minutes = TIme / 60;
		int32 Seconds = TIme % 60;

		FString TimeString = FString::Printf(TEXT("%d:%02d"), Minutes, Seconds);
		
		Text_Timer->SetText(FText::FromString(TimeString));
	}
}


