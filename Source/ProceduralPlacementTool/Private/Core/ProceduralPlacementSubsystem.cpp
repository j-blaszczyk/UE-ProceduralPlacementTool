#include "Core/ProceduralPlacementSubsystem.h"
#include "ProceduralPlacementToolLog.h"

void UProceduralPlacementSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	UE_LOG(
		ProceduralPlacementToolLog,
		Display,
		TEXT("Procedural placement subsystem initialized")
		)
}

void UProceduralPlacementSubsystem::Deinitialize()
{
	Super::Deinitialize();
	UE_LOG(
		ProceduralPlacementToolLog,
		Display,
		TEXT("Procedural placement subsystem de-initialized")
		)
}
