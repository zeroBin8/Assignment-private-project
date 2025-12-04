#include "Game/DXGameStateBase.h"
#include "DedicatedX/DedicatedX.h"

#include "Net/UnrealNetwork.h"

void ADXGameStateBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ThisClass, TheifPlayerControllerCount);
	DOREPLIFETIME(ThisClass, MatchState);
}
