#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "DXGameStateBase.generated.h"

UENUM(BlueprintType)
enum class EMatchState : uint8
{
	None,
	Waiting,
	Playing,
	Ending,
	End
};

UCLASS()
class DEDICATEDX_API ADXGameStateBase : public AGameStateBase
{
	GENERATED_BODY()
	
#pragma region ADXGameStateBase Override

public:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

#pragma endregion

public:
	UPROPERTY(Replicated, VisibleAnywhere, BlueprintReadOnly)
	int32 TheifPlayerControllerCount = 0;

	UPROPERTY(Replicated, VisibleAnywhere, BlueprintReadOnly)
	EMatchState MatchState = EMatchState::Waiting;
};
