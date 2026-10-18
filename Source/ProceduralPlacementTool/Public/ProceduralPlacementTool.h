// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Modules/ModuleManager.h"

class FProceduralPlacementTool : public IModuleInterface
{
public:
	
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;

private:
	void RegisterMenus();
	TSharedRef<SDockTab> SpawnProceduralPlacementToolWindow(
		const FSpawnTabArgs& SpawnTabArgs);
	void OpenProceduralPlacementToolWindow();
	static const FName ToolTabName;
};
