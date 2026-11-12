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
	);
}

void UProceduralPlacementSubsystem::Deinitialize()
{
	Super::Deinitialize();
	UE_LOG(
		LogProceduralPlacement,
		Display,
		TEXT("Procedural placement subsystem de-initialized")
	);
}

UPlacementSettings* UProceduralPlacementSubsystem::GetPlacementSettings() const
{
	return PlacementSettings;
}

void UProceduralPlacementSubsystem::PlaceMeshes()
{
	FRandomStream RandomStream{PlacementSettings->RandomizationSeed};
	for (int i = 0; i < PlacementSettings->MeshCount; i++)
	{
		FVector RandomLocation = GetRandomLocationFromVolume(RandomStream, GetPlacementSettings()->PlacementVolume.Get());
	}
}

FVector UProceduralPlacementSubsystem::GetRandomLocationFromVolume(FRandomStream& RandomStream, AVolume* Volume)
{
	FTransform VolumeTransform = Volume->GetTransform();
	FVector PointInBox = RandomStream.RandPointInBox(Volume->GetBounds().GetBox());
	return VolumeTransform.TransformPosition(PointInBox);
}
