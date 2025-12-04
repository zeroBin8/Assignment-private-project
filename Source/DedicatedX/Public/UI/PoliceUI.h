#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PoliceUI.generated.h"

class UTextBlock;

UCLASS()
class DEDICATEDX_API UPoliceUI : public UUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Text_Timer;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Text_Life;

	void SetPoliceTimerText(int32 TIme);
	void SetPlayerLifeText(int32 Life);
};
