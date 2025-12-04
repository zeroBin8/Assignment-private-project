#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "LobbyPlayerList.generated.h"

class UTextBlock;

UCLASS()
class DEDICATEDX_API ULobbyPlayerList : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TextBlock_PlayerName;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TextBlock_Ready;

	void SetPlayerListName(const FString& InName);
	void SetReady(bool bReady);
	
};
