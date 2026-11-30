// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Commandlets/Commandlet.h"
#include "EnsureLevelBlueprintCommandlet.generated.h"

/**
 * Utility commandlet that makes sure the target level owns a Level Blueprint.
 * Usage: UnrealEditor-Cmd.exe <project> -run=EnsureLevelBlueprint
 */
UCLASS()
class UEnsureLevelBlueprintCommandlet : public UCommandlet
{
	GENERATED_UCLASS_BODY()

public:
	virtual int32 Main(const FString& Params) override;
};
