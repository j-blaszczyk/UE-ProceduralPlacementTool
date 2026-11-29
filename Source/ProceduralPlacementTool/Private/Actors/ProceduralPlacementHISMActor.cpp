#include "ProceduralPlacementHISMActor.h"

#include "Components/HierarchicalInstancedStaticMeshComponent.h"


AProceduralPlacementHISMActor::AProceduralPlacementHISMActor()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AProceduralPlacementHISMActor::BeginPlay()
{
	Super::BeginPlay();
}

UHierarchicalInstancedStaticMeshComponent* AProceduralPlacementHISMActor::GetOrCreateHISM(
	UStaticMesh* StaticMesh)
{
	if (!StaticMesh) return nullptr;

	for (const auto& component : HISMComponents)
	{
		if (component->GetStaticMesh() == StaticMesh)
		{
			return component;
		}
	}
	
	auto createdHISM = NewObject<UHierarchicalInstancedStaticMeshComponent>(
		this,
		*FString::Printf(TEXT("HISM_%s"),*StaticMesh->GetName()));


	createdHISM->SetMobility(EComponentMobility::Type::Static);
	createdHISM->SetFlags(RF_Transactional);
	createdHISM->SetStaticMesh(StaticMesh);
	createdHISM->RegisterComponent();
	createdHISM->AttachToComponent(GetRootComponent(), FAttachmentTransformRules::KeepRelativeTransform);
	AddInstanceComponent(createdHISM);
	HISMComponents.Add(createdHISM);
	return createdHISM;  
}

void AProceduralPlacementHISMActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
