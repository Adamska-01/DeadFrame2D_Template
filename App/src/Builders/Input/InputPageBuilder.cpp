#include "Builders/Input/InputPageBuilder.h"
#include "Components/Input/ControllerViewComponent.h"
#include "Components/Input/HoldToExitComponent.h"
#include "Components/Input/KeyboardViewComponent.h"
#include "Components/Input/MouseViewComponent.h"
#include "Constants/UI/InputLayout.h"
#include "Constants/UI/Palette.h"
#include "Scenes/ExampleScene.h"
#include "Utilities/Rendering/PixelImage.h"
#include "Utilities/Scene/SceneSetup.h"
#include "Utilities/UI/UIFactory.h"
#include <Engine/ECS/System/Scene/SceneManager.h>
#include <string>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Data;
using namespace Constants::InputLayout;
using namespace Constants::Palette;


namespace
{
	constexpr float DEVICE_TOP = 632.0f;

	constexpr float DEVICE_HEIGHT = 408.0f;

	constexpr float DEVICE_GAP = 20.0f;

	constexpr float KEYBOARD_WIDTH = 996.0f;

	constexpr float MOUSE_WIDTH = 300.0f;

	constexpr float BACK_WIDTH = 170.0f;

	constexpr int FLOOR_DOT_SPACING = 36;

	const Color FLOOR_COLOR{ 0x0e, 0x0f, 0x13, 255 };

	const Color FLOOR_DOT_COLOR{ 0x26, 0x28, 0x31, 255 };


	ObjectHandle<GameObject> CreatePanel(
		const ObjectHandle<GameObject>& canvasObject,
		const Vector2F& position,
		float width,
		const std::string& name)
	{
		auto panel = UIFactory::CreateBox(canvasObject, position, { width, DEVICE_HEIGHT }, "device-panel")->GetGameObject();

		auto title = UIFactory::CreateLabel(panel, name, { 22.0f, 18.0f }, { width - 44.0f, 18.0f }, 14.0f,
			MUTED_COLOR, TextAlignment::LEFT);
		title->GetGameObject()->GetComponent<RectTransform>()->AddClass("title");

		return panel;
	}
}


namespace InputPageBuilder
{
	void CreateFloor(const Vector2F& targetSize, float uiScale)
	{
		auto size = Vector2I(
			static_cast<int>((PAGE_WIDTH - MARGIN * 2.0f) * uiScale),
			static_cast<int>(STAGE_HEIGHT * uiScale));

		PixelImage image(size);

		for (auto y = 0; y < size.y; ++y)
		{
			for (auto x = 0; x < size.x; ++x)
			{
				auto isEdge = x == 0 || y == 0 || x == size.x - 1 || y == size.y - 1;
				auto isDot = x % FLOOR_DOT_SPACING < 2 && y % FLOOR_DOT_SPACING < 2;
				auto color = isDot ? FLOOR_DOT_COLOR : FLOOR_COLOR;

				image.SetPixel(x, y, isEdge ? EDGE_COLOR : color);
			}
		}

		auto floor = SceneSetup::CreateObject({ 0.0f, (STAGE_TOP + STAGE_HEIGHT * 0.5f - PAGE_HEIGHT * 0.5f) * uiScale });

		SceneSetup::AddSprite(floor, image.Register(), size, -10);
	}

	void CreateHeader(const ObjectHandle<GameObject>& canvasObject, float canvasWidth)
	{
		auto left = (canvasWidth - PAGE_WIDTH) * 0.5f + MARGIN;
		auto backLeft = left + PAGE_WIDTH - MARGIN * 2.0f - BACK_WIDTH;

		auto title = UIFactory::CreateLabel(canvasObject, "Input Playground", { left, 28.0f }, { 700.0f, 40.0f }, 34.0f,
			TEXT_COLOR, TextAlignment::LEFT);
		title->GetGameObject()->GetComponent<RectTransform>()->AddClass("title");

		UIFactory::CreateLabel(canvasObject, "Pop the targets. Every key and button answers back.",
			{ left, 76.0f }, { 900.0f, 22.0f }, 17.0f, MUTED_COLOR, TextAlignment::LEFT);

		auto backButton = UIFactory::CreateButton(canvasObject, "Back", { backLeft, 30.0f }, { BACK_WIDTH, 46.0f })
			->GetButton();
		backButton->OnClick.AddHandle(backButton, []() { SceneManager::LoadScene<ExampleScene>(); });

		UIFactory::CreateBox(canvasObject, { backLeft, 80.0f }, { BACK_WIDTH, 4.0f }, "well");
		auto fill = UIFactory::CreateBox(canvasObject, { backLeft, 80.0f }, { 0.0f, 4.0f }, "trigger-fill");

		UIFactory::CreateLabel(canvasObject, "or hold Esc / B", { backLeft - 230.0f, 44.0f }, { 214.0f, 18.0f }, 14.0f,
			DIM_COLOR, TextAlignment::RIGHT);

		canvasObject->AddComponent<HoldToExitComponent>(backButton, fill, BACK_WIDTH);
	}

	void CreateDevicePanels(const ObjectHandle<GameObject>& canvasObject, const Vector2F& pageTopLeft)
	{
		auto top = pageTopLeft + Vector2F(0.0f, DEVICE_TOP);

		auto mouseLeft = MARGIN + KEYBOARD_WIDTH + DEVICE_GAP;
		auto controllerLeft = mouseLeft + MOUSE_WIDTH + DEVICE_GAP;
		auto controllerWidth = PAGE_WIDTH - MARGIN - controllerLeft;

		CreatePanel(canvasObject, top + Vector2F(MARGIN, 0.0f), KEYBOARD_WIDTH, "Keyboard")
			->AddComponent<KeyboardViewComponent>()->Build({ 22.0f, 60.0f });

		CreatePanel(canvasObject, top + Vector2F(mouseLeft, 0.0f), MOUSE_WIDTH, "Mouse")
			->AddComponent<MouseViewComponent>()->Build(MOUSE_WIDTH * 0.5f, 78.0f);

		CreatePanel(canvasObject, top + Vector2F(controllerLeft, 0.0f), controllerWidth, "Controller")
			->AddComponent<ControllerViewComponent>()->Build(controllerWidth, 70.0f);
	}
}