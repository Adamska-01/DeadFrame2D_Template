#include "Components/Input/ControllerViewComponent.h"
#include "Components/Input/DiscoveryBarComponent.h"
#include "Components/Input/HoldToExitComponent.h"
#include "Components/Input/KeyboardViewComponent.h"
#include "Components/Input/MouseViewComponent.h"
#include "Components/Input/PlaygroundComponent.h"
#include "Constants/Paths/AppPaths.h"
#include "Scenes/ExampleScene.h"
#include "Scenes/InputShowcaseScene.h"
#include <cmath>
#include <Core/Context/Systems/Graphics/TextureManager.h>
#include <Core/Context/Systems/Rendering/Renderer.h>
#include <cstdint>
#include <Engine/Blueprints/UI/ButtonBlueprint.h>
#include <Engine/ECS/Component/Input/PlayerInput.h>
#include <Engine/ECS/Component/Rendering/Camera/Camera.h>
#include <Engine/ECS/Component/Rendering/SpriteRenderer.h>
#include <Engine/ECS/Component/Transform.h>
#include <Engine/ECS/Component/UI/Canvas.h>
#include <Engine/ECS/System/Scene/SceneManager.h>
#include <string>
#include <vector>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Data;
using namespace DF2D::Constants;


namespace
{
	// --- Layout, in canvas units, for a 1920x1080 canvas and centred on any other ------------------
	constexpr float PAGE_WIDTH = 1920.0f;
	constexpr float PAGE_HEIGHT = 1080.0f;
	constexpr float MARGIN = 40.0f;
	constexpr float STAGE_TOP = 112.0f;
	constexpr float STAGE_HEIGHT = 500.0f;
	constexpr float DISCOVERY_TOP = STAGE_TOP + STAGE_HEIGHT - 62.0f;
	constexpr float DEVICE_TOP = 632.0f;
	constexpr float DEVICE_HEIGHT = 408.0f;
	constexpr float KEYBOARD_WIDTH = 996.0f;
	constexpr float MOUSE_WIDTH = 300.0f;
	constexpr float DEVICE_GAP = 20.0f;
	constexpr float BACK_WIDTH = 170.0f;

	const Color FLOOR_COLOR{ 0x0e, 0x0f, 0x13, 255 };
	const Color FLOOR_DOT_COLOR{ 0x26, 0x28, 0x31, 255 };
	const Color FLOOR_EDGE_COLOR{ 0x33, 0x33, 0x3d, 255 };
}


void InputShowcaseScene::CreateFloor(const Vector2F& targetSize, float uiScale)
{
	auto* textureManager = SceneManager::GetCoreContext().textureManager;

	if (textureManager == nullptr)
		return;

	auto size = Vector2I(
		static_cast<int>((PAGE_WIDTH - MARGIN * 2.0f) * uiScale),
		static_cast<int>(STAGE_HEIGHT * uiScale));

	std::vector<uint8_t> pixels(static_cast<size_t>(size.x) * static_cast<size_t>(size.y) * 4);

	for (auto y = 0; y < size.y; ++y)
	{
		for (auto x = 0; x < size.x; ++x)
		{
			auto isEdge = x == 0 || y == 0 || x == size.x - 1 || y == size.y - 1;
			auto color = isEdge ? FLOOR_EDGE_COLOR : x % 36 < 2 && y % 36 < 2 ? FLOOR_DOT_COLOR : FLOOR_COLOR;
			auto offset = static_cast<size_t>(y * size.x + x) * 4;

			pixels[offset + 0] = color.r;
			pixels[offset + 1] = color.g;
			pixels[offset + 2] = color.b;
			pixels[offset + 3] = 255;
		}
	}

	auto floorObject = GameObject::Instantiate<GameObject>();
	floorObject->GetTransform()->SetWorldPosition(
		{ 0.0f, (STAGE_TOP + STAGE_HEIGHT * 0.5f - PAGE_HEIGHT * 0.5f) * uiScale });

	auto sprite = floorObject->AddComponent<SpriteRenderer>(textureManager->RegisterGeneratedTexture(pixels, size));
	sprite->SetDrawSize(size);
	sprite->SetSortOrder(sprite->GetSortOrder() - 10);
}

void InputShowcaseScene::CreateHeader(const ObjectHandle<GameObject>& canvasObject, float canvasWidth)
{
	auto left = (canvasWidth - PAGE_WIDTH) * 0.5f + MARGIN;
	auto right = left + PAGE_WIDTH - MARGIN * 2.0f;

	auto title = InputView::CreateLabel(canvasObject, "Input Playground", { left, 28.0f }, { 700.0f, 40.0f }, 34.0f,
		InputView::TEXT_COLOR, TextAlignment::LEFT);
	title->GetGameObject()->GetComponent<RectTransform>()->AddClass("title");

	InputView::CreateLabel(canvasObject, "Pop the targets. Every key and button answers back.",
		{ left, 76.0f }, { 900.0f, 22.0f }, 17.0f, InputView::MUTED_COLOR, TextAlignment::LEFT);

	auto backLeft = right - BACK_WIDTH;

	auto backObject = GameObject::Instantiate<ButtonBlueprint>("Back", UIAnchor::TOP_LEFT, Vector2F(backLeft, 30.0f), Vector2F(BACK_WIDTH, 46.0f));
	backObject->SetParent(canvasObject);

	auto backButton = backObject->GetButton();
	backButton->OnClick.AddHandle(backButton, []() { SceneManager::LoadScene<ExampleScene>(); });

	InputView::CreateBox(canvasObject, { backLeft, 80.0f }, { BACK_WIDTH, 4.0f }, "well");
	auto fill = InputView::CreateBox(canvasObject, { backLeft, 80.0f }, { 0.0f, 4.0f }, "trigger-fill");

	InputView::CreateLabel(canvasObject, "or hold Esc / B", { backLeft - 230.0f, 44.0f }, { 214.0f, 18.0f }, 14.0f,
		InputView::DIM_COLOR, TextAlignment::RIGHT);

	canvasObject->AddComponent<HoldToExitComponent>(backButton, fill, BACK_WIDTH);
}

void InputShowcaseScene::Enter()
{
	auto coreContext = SceneManager::GetCoreContext();

	auto cameraObject = GameObject::Instantiate<GameObject>();
	cameraObject->AddComponent<Camera>();

	auto canvasObject = GameObject::Instantiate<GameObject>();
	auto canvas = canvasObject->AddComponent<Canvas>();
	canvas->LoadStyleSheet(std::string(Constants::Paths::Files::THEME_STYLESHEET));
	canvas->LoadStyleSheet(std::string(Constants::Paths::Files::EXAMPLE_STYLESHEET));
	canvas->LoadStyleSheet(std::string(Constants::Paths::Files::INPUT_STYLESHEET));

	// The canvas has not been initialised yet, so this works out the scale factor it will arrive at.
	auto target = coreContext.renderer->GetResolutionTarget();
	auto reference = canvas->GetReferenceResolution();

	auto uiScale = std::sqrt(
		(static_cast<float>(target.x) / static_cast<float>(reference.x))
		* (static_cast<float>(target.y) / static_cast<float>(reference.y)));

	auto targetSize = Vector2F(static_cast<float>(target.x), static_cast<float>(target.y));
	auto canvasSize = targetSize * (1.0f / uiScale);
	auto pageLeft = (canvasSize.x - PAGE_WIDTH) * 0.5f;
	auto pageTop = (canvasSize.y - PAGE_HEIGHT) * 0.5f;

	// No UINavigator: arrows, Space, A and the rest belong to the playground here
	auto playerInput = canvasObject->AddComponent<PlayerInput>("Player1");

	CreateFloor(targetSize, uiScale);
	CreateHeader(canvasObject, canvasSize.x);

	// --- Playground and the things to try in it ---
	auto discoveries = canvasObject->AddComponent<DiscoveryBarComponent>();
	discoveries->Build(
		{ pageLeft + MARGIN + 14.0f, pageTop + DISCOVERY_TOP },
		PAGE_WIDTH - MARGIN * 2.0f - 28.0f);

	// World coordinates of the part of the floor above the cards
	auto toWorld = [uiScale](float x, float y)
	{
		return Vector2F((x - PAGE_WIDTH * 0.5f) * uiScale, (y - PAGE_HEIGHT * 0.5f) * uiScale);
	};

	auto bounds = PlaygroundComponent::Bounds
	{
		.min = toWorld(MARGIN, STAGE_TOP),
		.max = toWorld(PAGE_WIDTH - MARGIN, DISCOVERY_TOP - 8.0f)
	};

	auto playground = GameObject::Instantiate<GameObject>()->AddComponent<PlaygroundComponent>(bounds, targetSize * 0.5f, discoveries);
	playground->Build(playerInput);

	// --- Devices ---
	auto createPanel = [&](float x, float width, const std::string& name)
	{
		auto panel = InputView::CreateBox(canvasObject, { pageLeft + x, pageTop + DEVICE_TOP }, { width, DEVICE_HEIGHT }, "device-panel");

		InputView::CreateLabel(panel->GetGameObject(), name, { 22.0f, 18.0f }, { width - 44.0f, 18.0f }, 14.0f,
			InputView::MUTED_COLOR, TextAlignment::LEFT)->GetGameObject()->GetComponent<RectTransform>()->AddClass("title");

		return panel->GetGameObject();
	};

	auto controllerLeft = MARGIN + KEYBOARD_WIDTH + MOUSE_WIDTH + DEVICE_GAP * 2.0f;
	auto controllerWidth = PAGE_WIDTH - MARGIN - controllerLeft;

	createPanel(MARGIN, KEYBOARD_WIDTH, "Keyboard")
		->AddComponent<KeyboardViewComponent>()->Build({ 22.0f, 60.0f });

	createPanel(MARGIN + KEYBOARD_WIDTH + DEVICE_GAP, MOUSE_WIDTH, "Mouse")
		->AddComponent<MouseViewComponent>()->Build(MOUSE_WIDTH * 0.5f, 78.0f);

	createPanel(controllerLeft, controllerWidth, "Controller")
		->AddComponent<ControllerViewComponent>()->Build(controllerWidth, 70.0f);
}
