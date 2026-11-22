#pragma once

#include "CoreMinimal.h"


class UPlacementSettings;

class PROCEDURALPLACEMENTTOOL_API SProceduralPlacementToolWindow : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SProceduralPlacementToolWindow)
		{
		}

	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);
	FReply OnPlaceMeshesClicked();
	FReply OnRandomizeSeedClicked();

private:
	TObjectPtr<UPlacementSettings> PlacementSettings;
};
