#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "PlacementSettings.generated.h"

UCLASS()
class PROCEDURALPLACEMENTTOOL_API UPlacementSettings : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Placement")
	TSoftObjectPtr<AVolume> PlacementVolume = nullptr;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Placement")
	TObjectPtr<UStaticMesh> MeshToSpawn = nullptr;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Placement",
		meta=(UIMin=0.0, UIMax=90.0, ClampMin=0.0, ClampMax=90.0))
	float MaxSlopeAngleDegree = 45.0;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Placement", meta=(ClampMin = "1"))
	int32 MeshCount = 10;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Randomization")
	bool bRandomizeScale;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Randomization",
		meta=(EditCondition="bRandomizeScale", EditConditionHides))
	FVector2D ScaleRange = FVector2D(0.8, 1.2f);

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Randomization")
	bool bRandomizeYaw = true;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Randomization")
	int32 RandomizationSeed = 123;
};
