#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PlayerUI.generated.h"

class UTextBlock;

UCLASS()
class DEDICATEDX_API UPlayerUI : public UUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Text_Timer;

	

	void SetPlayerTimerText(int32 TIme);
	
};
