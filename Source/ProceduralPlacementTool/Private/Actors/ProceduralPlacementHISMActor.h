#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ProceduralPlacementHISMActor.generated.h"

class UHierarchicalInstancedStaticMeshComponent;

UCLASS()
class PROCEDURALPLACEMENTTOOL_API AProceduralPlacementHISMActor : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere)
	TArray<TObjectPtr<UHierarchicalInstancedStaticMeshComponent>> HISMComponents;
	UHierarchicalInstancedStaticMeshComponent* GetOrCreateHISM(UStaticMesh* StaticMesh);
	AProceduralPlacementHISMActor();

protected:
	virtual void BeginPlay() override;
public:
	virtual void Tick(float DeltaTime) override;
};
