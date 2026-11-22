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
	UPlacementSettings* CurrentPlacementSettings = GetPlacementSettings();
	if (!CurrentPlacementSettings)
	{
		UE_LOG(LogProceduralPlacement, Error, TEXT("Placement settings is not initialized"));
		return;
	}

	if (!CurrentPlacementSettings->MeshToSpawn)
	{
		UE_LOG(LogProceduralPlacement, Warning, TEXT("Mesh to spawn is not set"));
		return;
	}
	if (!CurrentPlacementSettings->PlacementVolume)
	{
		UE_LOG(LogProceduralPlacement, Warning, TEXT("Placement volume is not set"));
		return;
	}

	UWorld* World = GEditor->GetEditorWorldContext().World();

	if (!World)
	{
		UE_LOG(LogProceduralPlacement, Error, TEXT("There is no world in editor world context"));
		return;
	}

	FRandomStream RandomStream{PlacementSettings->RandomizationSeed};

	for (int i = 0; i < PlacementSettings->MeshCount; i++)
	{
		FVector RandomLocation = GetRandomLocationOnVolumeTop(RandomStream,
		                                                      CurrentPlacementSettings->PlacementVolume.Get());

		FHitResult HitResult;
		FVector LineTraceEndLocation = RandomLocation + (FVector::DownVector *
			CurrentPlacementSettings
			->PlacementVolume.Get()
			->GetBounds().BoxExtent.Z * 2.0);

		bool bDidHit = World->LineTraceSingleByChannel(HitResult,
		                                               RandomLocation,
		                                               LineTraceEndLocation,
		                                               ECC_Visibility);

		if (!bDidHit) continue;

		FVector HitLocation = HitResult.Location;
		FRotator HitNormalRotation = FRotationMatrix::MakeFromZ(HitResult.ImpactNormal).Rotator();
		World->SpawnActor(
			CurrentPlacementSettings->MeshToSpawn,
			&HitLocation,
			&HitNormalRotation,
			FActorSpawnParameters());
	}
}

FVector UProceduralPlacementSubsystem::GetRandomLocationOnVolumeTop(FRandomStream& RandomStream, AVolume* Volume)
{
	if (!Volume)
	{
		return FVector::ZeroVector;
	}

	const FBox LocalBox = Volume->CalculateComponentsBoundingBoxInLocalSpace(true);

	const FVector LocalPoint = FVector{
		RandomStream.FRandRange(LocalBox.Min.X, LocalBox.Max.X),
		RandomStream.FRandRange(LocalBox.Min.Y, LocalBox.Max.Y),
		LocalBox.Max.Z
	};

	return Volume->GetTransform().TransformPosition(LocalPoint);
}
