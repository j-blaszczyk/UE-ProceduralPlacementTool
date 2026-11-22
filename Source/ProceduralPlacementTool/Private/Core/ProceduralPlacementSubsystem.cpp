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
	FCollisionQueryParams CollisionQueryParams{};
	CollisionQueryParams.AddIgnoredActor(CurrentPlacementSettings->PlacementVolume.Get());
	FScopedSlowTask SlowTask{
		static_cast<float>(CurrentPlacementSettings->MeshCount),
		FText::FromString(TEXT("Placing meshes..."))};

	SlowTask.MakeDialog(true);
	
	const FScopedTransaction Transaction{FText::FromString("Procedural Placement: Place Mesh"), !GIsTransacting};
	World->Modify();

	float MinSlopeDot = FMath::Cos(FMath::DegreesToRadians(CurrentPlacementSettings->MaxSlopeAngleDegree));
	
	for (int i = 0; i < PlacementSettings->MeshCount; i++)
	{
		SlowTask.EnterProgressFrame(1.0,
			FText::Format(FText::FromString(TEXT("Placing mesh {0}/{1}")),
			i+1,
			PlacementSettings->MeshCount));

		if (SlowTask.ShouldCancel())
		{
			break;
		}
		
		FVector RandomLocation = GetRandomLocationOnVolumeTop(RandomStream,
		                                                      CurrentPlacementSettings->PlacementVolume.Get());

		// Always calculated to make sure that placement stays
		// the same while properties of rotation/scale randomization change
		
		float PotentialRandomScale = RandomStream
		.FRandRange(CurrentPlacementSettings->ScaleRange.X,CurrentPlacementSettings->ScaleRange.Y);

		float PotentialRandomYaw = RandomStream
		.FRandRange(0.0f,360.0f);
		
		FHitResult HitResult;
		FVector LineTraceEndLocation = RandomLocation + (FVector::DownVector *
			CurrentPlacementSettings
			->PlacementVolume.Get()
			->GetBounds().BoxExtent.Z * 2.0);

		bool bDidHit = World->LineTraceSingleByChannel(HitResult,
		                                               RandomLocation,
		                                               LineTraceEndLocation,
		                                               ECC_Visibility,
		                                               CollisionQueryParams);

		if (!bDidHit) continue;
		if (FVector::DotProduct(HitResult.ImpactNormal,FVector::UpVector) < MinSlopeDot) continue;
			
		FVector HitLocation = HitResult.Location;
		FRotator HitNormalRotation = FRotationMatrix::MakeFromZ(HitResult.ImpactNormal).Rotator();
		
		AActor* SpawnedActor = World->SpawnActor(
			CurrentPlacementSettings->MeshToSpawn,
			&HitLocation,
			&HitNormalRotation,
			FActorSpawnParameters{});

		if (!SpawnedActor)
		{
			UE_LOG(LogProceduralPlacement, Warning, TEXT("Mesh with index: %d could not be spawned"), i);
			continue;
		}
		
		if (CurrentPlacementSettings->bRandomizeScale)
		{
			SpawnedActor->SetActorRelativeScale3D(FVector(PotentialRandomScale));
		}

		if (CurrentPlacementSettings->bRandomizeYaw)
		{
			FRotator RandomizedYawRotator = FRotator(0,PotentialRandomYaw, 0);
			SpawnedActor->AddActorLocalRotation(RandomizedYawRotator);
		}
		
		CollisionQueryParams.AddIgnoredActor(SpawnedActor);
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
