#include "Builders/Particles/ParticleDockBuilder.h"
#include "Builders/Particles/ParticleStageBuilder.h"
#include "Components/Particles/ParticleLanesComponent.h"
#include "Constants/Paths/AppPaths.h"
#include "Constants/UI/ParticlesLayout.h"
#include "Scenes/ParticleShowcaseScene.h"
#include "Utilities/Scene/SceneSetup.h"


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace Constants::ParticlesLayout;


void ParticleShowcaseScene::Enter()
{
	SceneSetup::CreateCamera();

	auto canvas = SceneSetup::CreateCanvas(Constants::Paths::Files::PARTICLES_STYLESHEET);
	auto canvasObject = canvas->GetGameObject();
	auto uiScale = SceneSetup::GetCanvasScale(canvas);
	auto canvasSize = SceneSetup::GetTargetSize() * (1.0f / uiScale);

	auto laneWidth = (canvasSize.x - SCREEN_MARGIN * 2.0f) / static_cast<float>(PRESET_COUNT);
	auto meterWidth = laneWidth - CARD_GAP - CARD_PADDING * 3.0f - ACTION_WIDTH;

	auto lanes = canvasObject->AddComponent<ParticleLanesComponent>(meterWidth);

	ParticleStageBuilder::Build(canvasObject, canvasSize, uiScale, lanes);
	ParticleDockBuilder::Build(canvasObject, canvasSize, lanes);
}