#include "UI/PoliceBlind.h"
#include "Components/TextBlock.h"

void UPoliceBlind::SetCount(int32 RemainTime)
{
	if (IsValid(Text_HideTimer))
	{
		Text_HideTimer->SetText(FText::AsNumber(RemainTime));
	}
}
