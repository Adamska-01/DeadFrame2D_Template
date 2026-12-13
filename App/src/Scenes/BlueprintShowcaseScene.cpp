#include "Builders/Blueprints/BlueprintSheetBuilder.h"
#include "Builders/Blueprints/BlueprintSidebarBuilder.h"
#include "Components/Blueprints/SwingStationsComponent.h"
#include "Constants/Paths/AppPaths.h"
#include "Constants/UI/SidebarLayout.h"
#include "Scenes/BlueprintShowcaseScene.h"
#include "Utilities/Scene/SceneSetup.h"


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace Constants::SidebarLayout;


void BlueprintShowcaseScene::Enter()
{
	SceneSetup::CreateCamera();

	auto canvas = SceneSetup::CreateCanvas(Constants::Paths::Files::BLUEPRINT_STYLESHEET);
	auto canvasObject = canvas->GetGameObject();
	auto sheet = BlueprintSheetBuilder::LayOut(canvas);

	BlueprintSheetBuilder::CreateSheet(sheet);

	auto countText = BlueprintSheetBuilder::CreateCaptions(canvasObject, sheet);
	auto stations = canvasObject->AddComponent<SwingStationsComponent>(
		sheet, BlueprintSheetBuilder::CreateStations(canvasObject, sheet));

	BlueprintSidebarBuilder::Build(
		canvasObject,
		SceneSetup::GetTargetSize().y / sheet.uiScale - SCREEN_MARGIN * 2.0f,
		stations,
		countText);
}