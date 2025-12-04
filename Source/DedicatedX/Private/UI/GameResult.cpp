#include "UI/GameResult.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"

void UGameResult::NativeConstruct()
{
	Super::NativeConstruct();

	if (false == ReturnToTitleButton.Get()->OnClicked.IsAlreadyBound(this, &ThisClass::OnReturnToTitleButtonClicked))
	{
		ReturnToTitleButton.Get()->OnClicked.AddDynamic(this, &ThisClass::OnReturnToTitleButtonClicked);
	}
}

void UGameResult::OnReturnToTitleButtonClicked()
{
	UGameplayStatics::OpenLevel(GetWorld(), FName(TEXT("Title")), true);
}
