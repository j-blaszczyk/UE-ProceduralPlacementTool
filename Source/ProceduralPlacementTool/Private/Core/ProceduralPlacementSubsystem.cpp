#include "Core/ProceduralPlacementSubsystem.h"
#include "LogProceduralPlacement.h"
#include "Settings/PlacementSettings.h"

void UProceduralPlacementSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	PlacementSettings = NewObject<UPlacementSettings>(this);

	UE_LOG(
		LogProceduralPlacement,
		Display,
		TEXT("Procedural placement subsystem initialized")
	)
}

void UProceduralPlacementSubsystem::Deinitialize()
{
	Super::Deinitialize();
	UE_LOG(
		LogProceduralPlacement,
		Display,
		TEXT("Procedural placement subsystem de-initialized")
	)
}

UPlacementSettings* UProceduralPlacementSubsystem::GetPlacementSettings() const
{
	return PlacementSettings;
}

void UProceduralPlacementSubsystem::PlaceMeshes()
{
	
}
