#include "ProceduralPlacementTool.h"

#include "UI/SProceduralPlacementToolWindow.h"

IMPLEMENT_MODULE(FProceduralPlacementTool, ProceduralPlacementTool);

const FName FProceduralPlacementTool::ToolTabName(TEXT("ProceduralPlacementTool"));

void FProceduralPlacementTool::StartupModule()
{
	UToolMenus::RegisterStartupCallback(
		FSimpleMulticastDelegate::FDelegate::CreateRaw(this,
		                                               &FProceduralPlacementTool::RegisterMenus));

	FGlobalTabmanager::Get()->RegisterNomadTabSpawner(
		                        ToolTabName,
		                        FOnSpawnTab::CreateRaw(
			                        this, &FProceduralPlacementTool::SpawnProceduralPlacementToolWindow))
	                        .SetDisplayName(FText::FromString(TEXT("Procedural Placement Tool")))
	                        .SetMenuType(ETabSpawnerMenuType::Hidden);
}

void FProceduralPlacementTool::ShutdownModule()
{
	FGlobalTabmanager::Get()->UnregisterNomadTabSpawner(ToolTabName);
	UToolMenus::Get()->UnRegisterStartupCallback(this);
	UToolMenus::Get()->UnregisterOwner(this);
}

void FProceduralPlacementTool::RegisterMenus()
{
	FToolMenuOwnerScoped OwnerScoped(this);

	UToolMenu* Menu = UToolMenus::Get()->ExtendMenu(
		"LevelEditor.MainMenu.Tools"
	);

	FToolMenuSection& Section = Menu->FindOrAddSection("Tools");

	Section.AddMenuEntry(
		"OpenProceduralPlacementTool",
		FText::FromString(TEXT("Procedural Placement Tool")),
		FText::FromString(TEXT("Open Procedural Placement Tool")),
		FSlateIcon(),
		FUIAction(
			FExecuteAction::CreateRaw(
				this,
				&FProceduralPlacementTool::OpenProceduralPlacementToolWindow
			)
		)
	);
}

TSharedRef<SDockTab> FProceduralPlacementTool::SpawnProceduralPlacementToolWindow(
	const FSpawnTabArgs& SpawnTabArgs)
{
	return SNew(SDockTab)
		.TabRole(ETabRole::NomadTab)
		[
			SNew(SProceduralPlacementToolWindow)
		];
}

void FProceduralPlacementTool::OpenProceduralPlacementToolWindow()
{
	FGlobalTabmanager::Get()->TryInvokeTab(ToolTabName);
}
