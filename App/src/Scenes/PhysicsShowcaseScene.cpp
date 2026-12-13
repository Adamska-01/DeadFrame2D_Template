#include "Builders/Physics/PhysicsLevelBuilder.h"
#include "Builders/Physics/PhysicsSidebarBuilder.h"
#include "Components/Physics/BodyDropperComponent.h"
#include "Constants/Physics/PhysicsShowcaseSizes.h"
#include "Constants/UI/SidebarLayout.h"
#include "Scenes/PhysicsShowcaseScene.h"
#include "Utilities/Scene/SceneSetup.h"
#include <cmath>
#include <Core/Context/Systems/Physics/PhysicsEngine2D.h>
#include <Engine/ECS/System/Scene/SceneManager.h>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace Constants::PhysicsShowcaseSizes;
using namespace Constants::SidebarLayout;


namespace
{
	/** @brief Launch height as a fraction of the pen's height. */
	constexpr float BOOST_HEIGHT_FRACTION = 0.4f;
}


PlayArea PhysicsShowcaseScene::LayOutPlayArea(float uiScale) const
{
	auto target = SceneSetup::GetTargetSize();

	// Leave one margin on each side. Whole, even pixels keep the 1:1 drawing sharp.
	auto stageLeft = std::round(SCREEN_MARGIN * uiScale);
	auto stageTop = std::round(SCREEN_MARGIN * uiScale);

	auto stageWidth = 2.0f * std::round((target.x - (SCREEN_MARGIN * 2.0f + SIDEBAR_WIDTH) * uiScale - stageLeft) * 0.5f);
	auto stageHeight = 2.0f * std::round((target.y - SCREEN_MARGIN * uiScale - stageTop) * 0.5f);

	// World (0, 0) is the centre of the screen
	return PlayArea
	{
		.centerX = stageLeft + stageWidth * 0.5f - target.x * 0.5f,
		.halfWidth = stageWidth * 0.5f - WALL_THICKNESS,
		.topY = stageTop + WALL_THICKNESS - target.y * 0.5f,
		.floorY = stageTop + stageHeight - WALL_THICKNESS - target.y * 0.5f
	};
}

float PhysicsShowcaseScene::LaunchVelocityY(const PhysicsEngine2D* physicsEngine, const PlayArea& playArea) const
{
	if (physicsEngine == nullptr)
		return 0.0f;

	auto gravityY = physicsEngine->GetGravity().y;
	auto height = (playArea.floorY - playArea.topY)
		* BOOST_HEIGHT_FRACTION
		* physicsEngine->GetPhysicsConfig().meterPerPixel;

	// v = sqrt(2gh). Never updated, so the gravity slider changes the height reached.
	auto speed = std::sqrt(2.0f * std::fabs(gravityY) * height);

	return gravityY < 0.0f ? speed : -speed;
}

void PhysicsShowcaseScene::Enter()
{
	auto* physicsEngine = SceneManager::GetCoreContext().physicsEngine;

	// Canvas first: the pen is sized from the sidebar
	auto canvas = SceneSetup::CreateCanvas();
	auto canvasObject = canvas->GetGameObject();
	auto uiScale = SceneSetup::GetCanvasScale(canvas);
	auto playArea = LayOutPlayArea(uiScale);

	SceneSetup::CreateCamera();

	PhysicsLevelBuilder::CreatePen(playArea);

	auto boostPad = PhysicsLevelBuilder::CreateBoostPad(playArea, LaunchVelocityY(physicsEngine, playArea));
	auto dropper = canvasObject->AddComponent<BodyDropperComponent>(playArea, physicsEngine);

	PhysicsSidebarBuilder::Build(
		canvasObject,
		SceneSetup::GetTargetSize().y / uiScale - SCREEN_MARGIN * 2.0f,
		physicsEngine,
		dropper,
		boostPad);
}