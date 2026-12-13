#include "Builders/Input/InputPageBuilder.h"
#include "Components/Input/DiscoveryBarComponent.h"
#include "Components/Input/PlaygroundComponent.h"
#include "Constants/Input/PlayerNames.h"
#include "Constants/Paths/AppPaths.h"
#include "Constants/UI/InputLayout.h"
#include "Scenes/InputShowcaseScene.h"
#include "Utilities/Scene/SceneSetup.h"
#include <Engine/ECS/Component/Input/PlayerInput.h>
#include <string>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace Constants::InputLayout;


void InputShowcaseScene::Enter()
{
	SceneSetup::CreateCamera();

	auto canvas = SceneSetup::CreateCanvas(Constants::Paths::Files::INPUT_STYLESHEET);
	auto canvasObject = canvas->GetGameObject();
	auto uiScale = SceneSetup::GetCanvasScale(canvas);
	auto targetSize = SceneSetup::GetTargetSize();
	auto canvasSize = targetSize * (1.0f / uiScale);
	auto pageTopLeft = Vector2F((canvasSize.x - PAGE_WIDTH) * 0.5f, (canvasSize.y - PAGE_HEIGHT) * 0.5f);

	// No UINavigator: arrows, Space and A belong to the playground here
	auto playerInput = canvasObject->AddComponent<PlayerInput>(std::string(Constants::PlayerNames::PLAYER_ONE));

	InputPageBuilder::CreateFloor(targetSize, uiScale);
	InputPageBuilder::CreateHeader(canvasObject, canvasSize.x);

	auto discoveries = canvasObject->AddComponent<DiscoveryBarComponent>();
	discoveries->Build(
		pageTopLeft + Vector2F(MARGIN + 14.0f, DISCOVERY_TOP),
		PAGE_WIDTH - MARGIN * 2.0f - 28.0f);

	// Area above the cards, in world coordinates
	auto toWorld = [uiScale](float x, float y)
	{
		return Vector2F((x - PAGE_WIDTH * 0.5f) * uiScale, (y - PAGE_HEIGHT * 0.5f) * uiScale);
	};

	auto bounds = PlaygroundBounds
	{
		.min = toWorld(MARGIN, STAGE_TOP),
		.max = toWorld(PAGE_WIDTH - MARGIN, DISCOVERY_TOP - 8.0f)
	};

	auto playground = GameObject::Instantiate<GameObject>()->AddComponent<PlaygroundComponent>(bounds, targetSize * 0.5f, discoveries);
	playground->Build(playerInput);

	InputPageBuilder::CreateDevicePanels(canvasObject, pageTopLeft);
}