#include "Blueprints/ExampleBlueprint.h"
#include "Constants/Paths/AppPaths.h"
#include "Scenes/BlueprintShowcaseScene.h"
#include "Scenes/ExampleScene.h"
#include <cmath>
#include <Core/Math/Vector2.h>
#include <Data/Components/UI/Layout/UIAnchor.h>
#include <Engine/Blueprints/UI/ButtonBlueprint.h>
#include <Engine/Blueprints/UI/SliderBlueprint.h>
#include <Engine/Blueprints/UI/TextBlueprint.h>
#include <Engine/ECS/Component/Input/PlayerInput.h>
#include <Engine/ECS/Component/Rendering/Camera/Camera.h>
#include <Engine/ECS/Component/Transform.h>
#include <Engine/ECS/Component/UI/Canvas.h>
#include <Engine/ECS/Component/UI/Dropdown.h>
#include <Engine/ECS/Component/UI/Image.h>
#include <Engine/ECS/Component/UI/Layout/HorizontalLayoutGroup.h>
#include <Engine/ECS/Component/UI/Layout/VerticalLayoutGroup.h>
#include <Engine/ECS/Component/UI/RectTransform.h>
#include <Engine/ECS/Component/UI/Text.h>
#include <Engine/ECS/Component/UI/Toggle.h>
#include <Engine/ECS/Component/UI/UINavigator.h>
#include <Engine/ECS/System/Scene/SceneManager.h>
#include <string>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Data;
using namespace DF2D::Constants;


namespace
{
	// Layout is based on the renderer's fixed design resolution (1280x720).
	constexpr float PANEL_WIDTH = 620.0f;
	constexpr float PANEL_PADDING = 20.0f;
	constexpr float ROW_HEIGHT = 30.0f;
	constexpr float ROW_SPACING = 12.0f;
	constexpr float HEADING_HEIGHT = 22.0f;
	constexpr float LABEL_WIDTH = 150.0f;

	constexpr float CONTENT_WIDTH = PANEL_WIDTH - PANEL_PADDING * 2.0f;
	constexpr float ROW_GAP = 16.0f;

	/** @brief The column the numbers live in, wide enough for the longest of them. */
	constexpr float VALUE_WIDTH = 56.0f;

	constexpr float CONTROL_WIDTH = CONTENT_WIDTH - LABEL_WIDTH - ROW_GAP;

	/** @brief What is left of the row once the label, the number and the gaps have taken theirs. */
	constexpr float SLIDER_WIDTH = CONTENT_WIDTH - LABEL_WIDTH - VALUE_WIDTH - ROW_GAP * 2.0f;

	/** @brief Five rows and a heading, plus the gaps between them and the panel's own padding. */
	constexpr float PANEL_HEIGHT = PANEL_PADDING * 2.0f + HEADING_HEIGHT + ROW_HEIGHT * 5.0f + ROW_SPACING * 5.0f;

	/** @brief Offset from the bottom of the canvas, leaving room for the Back button. */
	constexpr float PANEL_BOTTOM_OFFSET = -150.0f;

	constexpr float SLIDER_HEIGHT = 20.0f;

	/** @brief High enough that the copies clear the control panel at the bottom of their swing. */
	constexpr float STAGE_Y = -95.0f;

	constexpr float INSTANCE_SPACING = 190.0f;

	/** @brief Bounded so a full swing stays between the subtitle above and the panel below. */
	constexpr float MAX_SWING = 70.0f;

	// Starting values used by both the controls and the scene.
	constexpr int INITIAL_COUNT = 3;
	constexpr float INITIAL_SIZE_PERCENT = 100.0f;
	constexpr float INITIAL_SPIN = 90.0f;
	constexpr float INITIAL_SWING = 40.0f;

	/** @brief Phase offset between neighbouring instances. */
	constexpr float PHASE_STEP = 0.8f;
}


void BlueprintShowcaseScene::CreateInstances()
{
	// Spawned on the centre line, not in a row: where each one belongs depends on how many are on
	// stage, and ApplyInstanceCount is the one place that works that out.
	for (size_t i = 0; i < MAX_INSTANCES; ++i)
	{
		instances.push_back(GameObject::Instantiate<ExampleBlueprint>(
			Vector2F(0.0f, STAGE_Y),
			PHASE_STEP * static_cast<float>(i)));
	}
}

template <typename ApplyFn>
void BlueprintShowcaseScene::ForEachInstance(ApplyFn&& apply)
{
	for (const auto& instance : instances)
	{
		if (instance != nullptr)
		{
			apply(instance);
		}
	}
}

ObjectHandle<GameObject> BlueprintShowcaseScene::CreateRow(const std::string& label)
{
	auto rowObject = GameObject::Instantiate<GameObject>();
	rowObject->SetParent(controlPanel);
	rowObject->AddComponent<RectTransform>()->SetSizeDelta({ CONTENT_WIDTH, ROW_HEIGHT });
	rowObject->AddComponent<HorizontalLayoutGroup>()->SetSpacing(ROW_GAP);
	rowObject->GetComponent<RectTransform>()->AddClass("row");

	auto labelObject = GameObject::Instantiate<GameObject>();
	labelObject->SetParent(rowObject);

	// Keep the label's rect smaller than the row so the row's alignment centres it with the control.
	auto labelRect = labelObject->AddComponent<RectTransform>();
	labelRect->SetSizeDelta({ LABEL_WIDTH, ROW_HEIGHT * 0.6f });
	labelRect->AddClass("row-label");

	auto labelText = labelObject->AddComponent<Text>();
	labelText->SetText(label);
	labelText->SetFontSize(16.0f);
	labelText->SetAlignment(TextAlignment::LEFT);
	labelText->SetWordWrap(false);

	return rowObject;
}

template <typename ApplyFn>
void BlueprintShowcaseScene::CreateSliderRow(
	const std::string& label,
	float minValue,
	float maxValue,
	float initialValue,
	const std::string& suffix,
	ApplyFn&& apply)
{
	auto row = CreateRow(label);

	auto sliderObject = GameObject::Instantiate<SliderBlueprint>(
		Vector2F(SLIDER_WIDTH, SLIDER_HEIGHT),
		minValue,
		maxValue,
		initialValue);
	sliderObject->SetParent(row);

	// Keep the value in its own column so it stays aligned and does not overlap the slider.
	auto valueObject = GameObject::Instantiate<GameObject>();
	valueObject->SetParent(row);

	auto valueRect = valueObject->AddComponent<RectTransform>();
	valueRect->SetSizeDelta({ VALUE_WIDTH, ROW_HEIGHT * 0.6f });
	valueRect->AddClass("row-value");

	auto valueText = valueObject->AddComponent<Text>();
	valueText->SetFontSize(15.0f);
	valueText->SetAlignment(TextAlignment::RIGHT);
	valueText->SetWordWrap(false);

	auto slider = sliderObject->GetSlider();

	slider->OnValueChanged.AddHandle(slider, [valueText, suffix](float value)
	{
		valueText->SetText(std::to_string(static_cast<int>(std::lround(value))) + suffix);
	});

	slider->OnValueChanged.AddHandle(slider, apply);

	// Apply the initial value to keep the scene state and display in sync.
	valueText->SetText(std::to_string(static_cast<int>(std::lround(initialValue))) + suffix);

	apply(initialValue);
}

void BlueprintShowcaseScene::ApplyInstanceCount(int count)
{
	// Re-centre the active instances whenever the quantity changes.
	auto firstX = -INSTANCE_SPACING * (static_cast<float>(count) - 1.0f) * 0.5f;

	for (size_t i = 0; i < instances.size(); ++i)
	{
		if (instances[i] == nullptr)
			continue;

		auto isOnStage = static_cast<int>(i) < count;

		instances[i]->SetActive(isOnStage);

		if (isOnStage)
		{
			instances[i]->GetMotion()->SetHomePosition(Vector2F(firstX + INSTANCE_SPACING * static_cast<float>(i), STAGE_Y));
		}
	}
}

void BlueprintShowcaseScene::ApplySpin()
{
	auto speed = spinReversed ? -spinSpeed : spinSpeed;

	ForEachInstance([speed](const ObjectHandle<ExampleBlueprint>& instance)
	{
		instance->GetMotion()->SetRotationSpeed(speed);
	});
}


void BlueprintShowcaseScene::Enter()
{
	// Camera (without one, nothing will render!)
	auto cameraObj = GameObject::Instantiate<GameObject>();
	cameraObj->AddComponent<Camera>();

	// Canvas
	auto canvasObject = GameObject::Instantiate<GameObject>();
	auto canvas = canvasObject->AddComponent<Canvas>();
	canvas->LoadStyleSheet(std::string(Constants::Paths::Files::THEME_STYLESHEET));
	canvas->LoadStyleSheet(std::string(Constants::Paths::Files::EXAMPLE_STYLESHEET));

	auto title = GameObject::Instantiate<TextBlueprint>("Blueprints", 44.0f, Vector2F(0.5f, 0.08f), 500.0f);
	title->SetParent(canvasObject);
	title->GetComponent<RectTransform>()->AddClass("title");

	auto subtitle = GameObject::Instantiate<TextBlueprint>(
		"A blueprint bundles components into a reusable, prefab-like GameObject type. "
		"The controls below are blueprints too, and they drive the ones on stage.",
		18.0f,
		Vector2F(0.5f, 0.16f),
		720.0f);
	subtitle->SetParent(canvasObject);
	subtitle->GetText()->SetColor(Color{ 0x9a, 0x9a, 0xa4, 255 });

	CreateInstances();

	controlPanel = GameObject::Instantiate<GameObject>();
	controlPanel->SetParent(canvasObject);

	auto panelRect = controlPanel->AddComponent<RectTransform>();
	panelRect->SetAnchorPreset(UIAnchor::BOTTOM_CENTER);
	panelRect->SetAnchoredPosition(Vector2F(0.0f, PANEL_BOTTOM_OFFSET));
	panelRect->SetSizeDelta(Vector2F(PANEL_WIDTH, PANEL_HEIGHT));
	panelRect->AddClass("card");

	controlPanel->AddComponent<Image>();

	auto panelLayout = controlPanel->AddComponent<VerticalLayoutGroup>();
	panelLayout->SetSpacing(ROW_SPACING);
	panelLayout->SetPadding(LayoutPadding{ PANEL_PADDING, PANEL_PADDING, PANEL_PADDING, PANEL_PADDING });

	auto headingObject = GameObject::Instantiate<GameObject>();
	headingObject->SetParent(controlPanel);
	headingObject->AddComponent<RectTransform>()->SetSizeDelta({ CONTENT_WIDTH, HEADING_HEIGHT });
	headingObject->GetComponent<RectTransform>()->AddClass("card-heading");

	auto headingText = headingObject->AddComponent<Text>();
	headingText->SetText("Live controls");
	headingText->SetFontSize(15.0f);
	headingText->SetAlignment(TextAlignment::LEFT);
	headingText->SetWordWrap(false);

	// Quantity: a handful of whole numbers, which is a list to pick from rather than a range to slide.
	auto quantityRow = CreateRow("Quantity");

	auto quantityObject = GameObject::Instantiate<GameObject>();
	quantityObject->SetParent(quantityRow);
	quantityObject->AddComponent<RectTransform>()->SetSizeDelta({ 110.0f, ROW_HEIGHT });

	auto quantityDropdown = quantityObject->AddComponent<Dropdown>();
	quantityDropdown->SetOptions({ "1", "2", "3", "4", "5" });
	quantityDropdown->SetSelectedIndex(INITIAL_COUNT - 1);
	quantityDropdown->OnValueChanged.AddHandle(quantityDropdown, [this](int index)
	{
		ApplyInstanceCount(index + 1);
	});

	ApplyInstanceCount(INITIAL_COUNT);

	CreateSliderRow("Size", 40.0f, 200.0f, INITIAL_SIZE_PERCENT, "%", [this](float value)
	{
		auto scale = value / 100.0f;

		ForEachInstance([scale](const ObjectHandle<ExampleBlueprint>& instance)
		{
			instance->GetTransform()->SetWorldScale(Vector2F(scale, scale));
		});
	});

	// Speed and direction are separate controls because direction is discrete.
	CreateSliderRow("Spin speed", 0.0f, 360.0f, INITIAL_SPIN, "/s", [this](float value)
	{
		spinSpeed = value;

		ApplySpin();
	});

	auto reverseRow = CreateRow("Reverse spin");

	auto reverseObject = GameObject::Instantiate<GameObject>();
	reverseObject->SetParent(reverseRow);
	reverseObject->AddComponent<RectTransform>()->SetSizeDelta({ 22.0f, 22.0f });

	auto reverseToggle = reverseObject->AddComponent<Toggle>();
	reverseToggle->SetIsOn(false);
	reverseToggle->OnValueChanged.AddHandle(reverseToggle, [this](bool isOn)
	{
		spinReversed = isOn;

		ApplySpin();
	});

	CreateSliderRow("Swing", 0.0f, MAX_SWING, INITIAL_SWING, "", [this](float value)
	{
		ForEachInstance([value](const ObjectHandle<ExampleBlueprint>& instance)
		{
			instance->GetMotion()->SetAmplitude(value);
		});
	});

	auto backButtonObj = GameObject::Instantiate<ButtonBlueprint>("Back", UIAnchor::BOTTOM_CENTER, Vector2F(0.0f, -40.0f));
	backButtonObj->SetParent(canvasObject);

	auto backButton = backButtonObj->GetButton();
	backButton->OnClick.AddHandle(backButton, []() { SceneManager::LoadScene<ExampleScene>(); });

	// Required for controller/keyboard navigation.
	canvasObject->AddComponent<PlayerInput>("Player1");

	auto navigator = canvasObject->AddComponent<UINavigator>();

	// Start navigation on the first control.
	navigator->SetFirstSelected(quantityDropdown);
}