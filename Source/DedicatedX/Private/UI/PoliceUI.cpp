#include "UI/PoliceUI.h"
#include "Components/TextBlock.h"

void UPoliceUI::SetPoliceTimerText(int32 TIme)
{
	if (IsValid(Text_Timer))
	{
		int32 Minutes = TIme / 60;
		int32 Seconds = TIme % 60;

		FString TimeString = FString::Printf(TEXT("%d:%02d"), Minutes, Seconds);

		Text_Timer->SetText(FText::FromString(TimeString));
	}
}

void UPoliceUI::SetPlayerLifeText(int32 Life)
{
	if (IsValid(Text_Life))
	{
		FString LifeString = FString::Printf(TEXT("Life: %d"), Life);

		Text_Life->SetText(FText::FromString(LifeString));
	}
}