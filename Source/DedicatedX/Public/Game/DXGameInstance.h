// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "DXGameInstance.generated.h"

/**
 * 
 */
UCLASS()
class DEDICATEDX_API UDXGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	int32 AllPlayerNum;
	
};
