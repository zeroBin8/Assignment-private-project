#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "HPText.generated.h"

class UDXStatusComponent;
class UTextBlock;


UCLASS()
class DEDICATEDX_API UHPText : public UUserWidget
{
	GENERATED_BODY()

public:
	UHPText(const FObjectInitializer& ObjectInitializer);

	virtual void NativeConstruct() override;

	void InitializeHPTextWidget(UDXStatusComponent* InStatusComponent);

	AActor* GetOwningActor() const { return OwningActor; }

	void SetOwningActor(AActor* InOwningActor) { OwningActor = InOwningActor; }

	UFUNCTION()
	void OnMaxHPChange(float InMaxHP);

	UFUNCTION()
	void OnCurrentHPChange(float InCurrentHP);

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget))
	TObjectPtr<UTextBlock> CurrentHPText;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (BindWidget))
	TObjectPtr<UTextBlock> MaxHPText;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<AActor> OwningActor;
};
