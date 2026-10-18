#pragma once

#include "CoreMinimal.h"
#include "Subsystems/UnrealEditorSubsystem.h"
#include "ProceduralPlacementSubsystem.generated.h"

UCLASS()
class PROCEDURALPLACEMENTTOOL_API UProceduralPlacementSubsystem : public UUnrealEditorSubsystem
{
	GENERATED_BODY()
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;
};
