#include "UI/HPText.h"
#include "Component/DXStatusComponent.h"
#include "Components/TextBlock.h"
#include "Player/DXCharacter.h"

UHPText::UHPText(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{

}

void UHPText::NativeConstruct()
{
	Super::NativeConstruct();

	ADXCharacter* OwningCharacter = Cast<ADXCharacter>(OwningActor);
	if (IsValid(OwningCharacter) == true)
	{
		OwningCharacter->SetHPTextWidget(this);
	}
}

void UHPText::InitializeHPTextWidget(UDXStatusComponent* InStatusComponent)
{
	OnMaxHPChange(InStatusComponent->GetMaxHP());
	OnCurrentHPChange(InStatusComponent->GetCurrentHP());
}

void UHPText::OnMaxHPChange(float InMaxHP)
{
	MaxHPText->SetText(FText::FromString(FString::SanitizeFloat(InMaxHP)));
}

void UHPText::OnCurrentHPChange(float InCurrentHP)
{
	CurrentHPText->SetText(FText::FromString(FString::SanitizeFloat(InCurrentHP)));
}
