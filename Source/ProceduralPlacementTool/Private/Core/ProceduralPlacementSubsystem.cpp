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
	UWorld* World = GEditor->GetEditorWorldContext().World();

	FRandomStream RandomStream{PlacementSettings->RandomizationSeed};
	for (int i = 0; i < PlacementSettings->MeshCount; i++)
	{
		FVector RandomLocation = GetRandomLocationFromVolume(RandomStream,
		                                                     GetPlacementSettings()->PlacementVolume.Get());

		FHitResult HitResult;
		bool bDidHit = World->LineTraceSingleByChannel(HitResult,
		                                               RandomLocation,
		                                               RandomLocation + (FVector::DownVector *
			                                               GetPlacementSettings()->
			                                               PlacementVolume.Get()->GetBounds().BoxExtent.Z * 2.0),
		                                               ECC_Visibility);

		if (!bDidHit) continue;

		FVector HitLocation = HitResult.Location;
		FRotator HitNormalRotation = FRotationMatrix::MakeFromZ(HitResult.ImpactNormal).Rotator();
		World->SpawnActor(
			GetPlacementSettings()->MeshToSpawn,
			&HitLocation,
			&HitNormalRotation,
			FActorSpawnParameters());
	}
}

FVector UProceduralPlacementSubsystem::GetRandomLocationFromVolume(FRandomStream& RandomStream, AVolume* Volume)
{
	if (!Volume)
	{
		return FVector::ZeroVector;
	}

	const FBox LocalBox = Volume->CalculateComponentsBoundingBoxInLocalSpace(true);
	const FVector LocalPoint = RandomStream.RandPointInBox(LocalBox);


	return Volume->GetTransform().TransformPosition(LocalPoint);
}
