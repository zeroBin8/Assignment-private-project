#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PoliceBlind.generated.h"

class UTextBlock;

UCLASS()
class DEDICATEDX_API UPoliceBlind : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(meta = (BIndWidget))
	TObjectPtr<UTextBlock> Text_HideTimer;

	void SetCount(int32 RemainTime);
	
};
