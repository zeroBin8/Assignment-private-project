#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "LobbyUI.generated.h"

class UVerticalBox;
class ULobbyPlayerList;
class UButton;
class UTextBlock;

UCLASS()
class DEDICATEDX_API ULobbyUI : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UVerticalBox> VerticalBox_PlayerList;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<ULobbyPlayerList> PlayerListEntryClass;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> Button_Ready;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TextBlock_StartTimer;
	
	virtual void NativeConstruct() override;

	UFUNCTION()
	void UpdatePlayerList();

	UFUNCTION()
	void OnReadyButtonClicked();

	void SetTimerText(int32 Time);

	void ResetTimerText();
};
