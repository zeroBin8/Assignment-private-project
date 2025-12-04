#pragma once

#include "CoreMinimal.h"
#include "Components/WidgetComponent.h"
#include "DXWidgetComponent.generated.h"


UCLASS()
class DEDICATEDX_API UDXWidgetComponent : public UWidgetComponent
{
	GENERATED_BODY()

public:
	virtual void InitWidget() override;
};
