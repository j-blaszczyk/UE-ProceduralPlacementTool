#include "UI/SProceduralPlacementToolWindow.h"
#include "PropertyEditorModule.h"
#include "Core/ProceduralPlacementSubsystem.h"
#include "Editor.h"
#include "ProceduralPlacementTool.h"
#include "Settings/PlacementSettings.h"

void SProceduralPlacementToolWindow::Construct(const FArguments& InArgs)
{
	UProceduralPlacementSubsystem* PlacementSubsystem = GEditor->GetEditorSubsystem<UProceduralPlacementSubsystem>();
	PlacementSettings = PlacementSubsystem->GetPlacementSettings();

	FPropertyEditorModule& PropertyEditorModule
		= FModuleManager::LoadModuleChecked<FPropertyEditorModule>("PropertyEditor");

	FDetailsViewArgs DetailsViewArgs;

	DetailsViewArgs.bAllowSearch = true;
	DetailsViewArgs.bHideSelectionTip = true;
	DetailsViewArgs.NameAreaSettings = FDetailsViewArgs::HideNameArea;

	TSharedRef<IDetailsView> DetailsView = PropertyEditorModule.CreateDetailView(DetailsViewArgs);
	DetailsView->SetObject(PlacementSettings);
	ChildSlot
	[
		SNew(SVerticalBox)
		+ SVerticalBox::Slot()
		.Padding(5.0f)
		.AutoHeight()
		[
			DetailsView
		]
		+ SVerticalBox::Slot()
		.Padding(5.0f)
		.AutoHeight()
		[
			SNew(SButton)
			.ButtonStyle(FAppStyle::Get(), "Button")
			.Text(FText::FromString(TEXT("Randomize Seed")))
			.OnClicked_UObject(this, &SProceduralPlacementToolWindow::OnRandomizeSeedClicked)
		]
		+ SVerticalBox::Slot()
		.Padding(5.0f)
		.AutoHeight()
		[
			SNew(SButton)
			.ButtonStyle(FAppStyle::Get(), "Button")
			.Text(FText::FromString(TEXT("Place meshes")))
			.OnClicked_UObject(this, &SProceduralPlacementToolWindow::OnPlaceMeshesClicked)
		]
	];
}

FReply SProceduralPlacementToolWindow::OnPlaceMeshesClicked()
{
	GEditor->GetEditorSubsystem<UProceduralPlacementSubsystem>()->PlaceMeshes();
	return FReply::Handled();
}

FReply SProceduralPlacementToolWindow::OnRandomizeSeedClicked()
{
	PlacementSettings->RandomizationSeed = FMath::Rand();
	return FReply::Handled();
}
