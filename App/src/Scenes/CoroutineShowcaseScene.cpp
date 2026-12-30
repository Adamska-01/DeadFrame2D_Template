#include "Builders/Coroutines/CoroutineSidebarBuilder.h"
#include "Builders/Coroutines/CoroutineStageBuilder.h"
#include "Components/Coroutines/CoroutineDemoComponent.h"
#include "Constants/Paths/AppPaths.h"
#include "Constants/UI/SidebarLayout.h"
#include "Scenes/CoroutineShowcaseScene.h"
#include "Utilities/Scene/SceneSetup.h"
#include <Engine/ECS/System/Scene/SceneManager.h>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace Constants::SidebarLayout;


void CoroutineShowcaseScene::Enter()
{
	SceneSetup::CreateCamera();

	auto canvas = SceneSetup::CreateCanvas(Constants::Paths::Files::COROUTINES_STYLESHEET);
	auto canvasObject = canvas->GetGameObject();
	auto canvasSize = SceneSetup::GetTargetSize() * (1.0f / SceneSetup::GetCanvasScale(canvas));

	auto stage = CoroutineStageBuilder::CreateStage(canvasObject, canvasSize);
	auto demo = canvasObject->AddComponent<CoroutineDemoComponent>(stage.lanes);

	CoroutineStageBuilder::CreateButtons(stage, demo);

	CoroutineSidebarBuilder::Build(canvasObject, canvasSize.y - SCREEN_MARGIN * 2.0f, demo);
}