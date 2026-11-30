// Copyright Epic Games, Inc. All Rights Reserved.

#include "EnsureLevelBlueprintCommandlet.h"

#include "Engine/Engine.h"
#include "Engine/Level.h"
#include "Engine/LevelScriptBlueprint.h"
#include "Engine/World.h"
#include "Misc/PackageName.h"
#include "UObject/Package.h"
#include "UObject/SavePackage.h"
#include "UObject/UObjectGlobals.h"

UEnsureLevelBlueprintCommandlet::UEnsureLevelBlueprintCommandlet(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

int32 UEnsureLevelBlueprintCommandlet::Main(const FString& Params)
{
	const FString MapPath = TEXT("/Game/FirstPerson/Lvl_FirstPerson");

	UPackage* Package = LoadPackage(nullptr, *MapPath, LOAD_None);
	if (!Package)
	{
		UE_LOG(LogTemp, Error, TEXT("Could not load package %s"), *MapPath);
		return 1;
	}

	UWorld* World = UWorld::FindWorldInPackage(Package);
	if (!World || !World->PersistentLevel)
	{
		UE_LOG(LogTemp, Error, TEXT("No world/level found in %s"), *MapPath);
		return 1;
	}

	// Creates the LevelScriptBlueprint, its generated class and the LevelScriptActor,
	// exactly as the "Level Blueprint" editor action does.
	ULevelScriptBlueprint* Blueprint = World->PersistentLevel->GetLevelScriptBlueprint();
	if (!Blueprint)
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to create the Level Blueprint"));
		return 1;
	}

	UE_LOG(LogTemp, Display, TEXT("Level Blueprint: %s (%d graphs)"),
		*Blueprint->GetPathName(), Blueprint->UbergraphPages.Num());

	Package->MarkPackageDirty();

	const FString Filename = FPackageName::LongPackageNameToFilename(
		MapPath, FPackageName::GetMapPackageExtension());
	FSavePackageArgs SaveArgs;
	SaveArgs.TopLevelFlags = RF_Public | RF_Standalone;
	if (!UPackage::SavePackage(Package, World, *Filename, SaveArgs))
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to save %s"), *Filename);
		return 1;
	}

	UE_LOG(LogTemp, Display, TEXT("Saved %s with its Level Blueprint"), *Filename);
	return 0;
}
