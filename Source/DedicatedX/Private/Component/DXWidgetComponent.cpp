#include "Component/DXWidgetComponent.h"
#include "UI/HPText.h"

void UDXWidgetComponent::InitWidget()
{
	Super::InitWidget();

	UHPText* HPText = Cast<UHPText>(GetWidget());
	if (IsValid(HPText) == true)
	{
		HPText->SetOwningActor(GetOwner());
	}
}
