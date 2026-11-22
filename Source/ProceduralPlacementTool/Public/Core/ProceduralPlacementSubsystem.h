#pragma once

#include "CoreMinimal.h"
#include "Subsystems/UnrealEditorSubsystem.h"
#include "ProceduralPlacementSubsystem.generated.h"

class UPlacementSettings;

UCLASS()
class PROCEDURALPLACEMENTTOOL_API UProceduralPlacementSubsystem : public UUnrealEditorSubsystem
{
	GENERATED_BODY()
public:
	UPROPERTY()
	TObjectPtr<UPlacementSettings> PlacementSettings;
public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;
	UPlacementSettings* GetPlacementSettings() const;
	void PlaceMeshes();
	static FVector GetRandomLocationOnVolumeTop(FRandomStream& RandomStream, AVolume* Volume);
};
