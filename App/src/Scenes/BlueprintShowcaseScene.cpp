#include "Blueprints/ExampleBlueprint.h"
#include "Constants/Paths/AppPaths.h"
#include "Scenes/BlueprintShowcaseScene.h"
#include "Scenes/ExampleScene.h"
#include <algorithm>
#include <cmath>
#include <Core/Context/Systems/Graphics/TextureManager.h>
#include <Core/Context/Systems/Rendering/Renderer.h>
#include <Core/Math/Color.h>
#include <Core/Math/Vector2.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <Data/Components/UI/Layout/UIAnchor.h>
#include <Engine/Blueprints/UI/ButtonBlueprint.h>
#include <Engine/Blueprints/UI/SliderBlueprint.h>
#include <Engine/ECS/Component/Input/PlayerInput.h>
#include <Engine/ECS/Component/Rendering/Camera/Camera.h>
#include <Engine/ECS/Component/Rendering/SpriteRenderer.h>
#include <Engine/ECS/Component/Transform.h>
#include <Engine/ECS/Component/UI/Canvas.h>
#include <Engine/ECS/Component/UI/Dropdown.h>
#include <Engine/ECS/Component/UI/Image.h>
#include <Engine/ECS/Component/UI/Layout/ContentSizeFitter.h>
#include <Engine/ECS/Component/UI/Layout/HorizontalLayoutGroup.h>
#include <Engine/ECS/Component/UI/Layout/VerticalLayoutGroup.h>
#include <Engine/ECS/Component/UI/RectTransform.h>
#include <Engine/ECS/Component/UI/Text.h>
#include <Engine/ECS/Component/UI/Toggle.h>
#include <Engine/ECS/Component/UI/UINavigator.h>
#include <Engine/ECS/System/Scene/SceneManager.h>
#include <string>
#include <vector>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Data;
using namespace DF2D::Constants;


namespace
{
	// --- Page ------------------------------------------------------------------------------------
	// The same two columns as the Physics scene: the stage on the left, a sidebar on the right.
	constexpr float SCREEN_MARGIN = 40.0f;
	constexpr float SIDEBAR_WIDTH = 520.0f;
	constexpr float SIDEBAR_PADDING = 32.0f;

	/** @brief The `.card` hairline. The sidebar is border-box, so this comes out of its width. */
	constexpr float SIDEBAR_BORDER = 1.0f;

	constexpr float CONTENT_WIDTH = SIDEBAR_WIDTH - (SIDEBAR_PADDING + SIDEBAR_BORDER) * 2.0f;

	/** @brief How far the sidebar's content sits from the right and bottom edges of the screen. */
	constexpr float CONTENT_INSET = SCREEN_MARGIN + SIDEBAR_BORDER + SIDEBAR_PADDING;


	// --- Sidebar content -------------------------------------------------------------------------
	constexpr float ITEM_SPACING = 12.0f;
	constexpr float SECTION_SPACER = 16.0f;

	constexpr float TITLE_HEIGHT = 52.0f;
	constexpr float HEADING_HEIGHT = 22.0f;

	constexpr float ROW_HEIGHT = 32.0f;
	constexpr float ROW_GAP = 16.0f;
	constexpr float LABEL_WIDTH = 120.0f;

	// SliderBlueprint hangs its number off the right of the bar: a 12dp gap, then a 56dp column.
	constexpr float SLIDER_VALUE_RESERVE = 68.0f;

	constexpr float CONTROL_WIDTH = CONTENT_WIDTH - LABEL_WIDTH - ROW_GAP - SLIDER_VALUE_RESERVE;

	constexpr float SLIDER_HEIGHT = 20.0f;
	constexpr float TOGGLE_SIZE = 22.0f;

	constexpr float ENTRY_HEIGHT = 48.0f;
	constexpr float ENTRY_PADDING = 16.0f;
	constexpr float ENTRY_NAME_WIDTH = 180.0f;
	constexpr float ENTRY_TEXT_HEIGHT = 20.0f;

	/** @brief The entry's 2dp accent edge and 1dp right edge, which come out of its width. */
	constexpr float ENTRY_BORDERS = 3.0f;

	constexpr float ENTRY_VALUE_WIDTH = CONTENT_WIDTH - ENTRY_BORDERS - ENTRY_PADDING * 2.0f - ENTRY_NAME_WIDTH;

	constexpr float BACK_BUTTON_HEIGHT = 52.0f;


	// --- Sheet -----------------------------------------------------------------------------------
	constexpr float CAPTION_INSET = 28.0f;

	/** @brief Grid pitch in pixels, and how many fine squares make a heavy one. */
	constexpr int GRID_CELL = 32;
	constexpr int GRID_MAJOR_EVERY = 5;

	constexpr int BRACKET_LENGTH = 36;
	constexpr int BRACKET_THICKNESS = 3;


	// --- Instances -------------------------------------------------------------------------------
	constexpr float MAX_INSTANCE_SPACING = 220.0f;

	/** @brief How many spacings the sheet is divided into when it is too narrow for the full one. */
	constexpr float SHEET_SPACINGS = 5.6f;

	/** @brief Bounded so a full swing stays on the sheet and clear of its captions. */
	constexpr float MAX_SWING = 70.0f;

	// Starting values used by both the controls and the scene.
	constexpr int INITIAL_COUNT = 3;
	constexpr float INITIAL_SIZE_PERCENT = 100.0f;
	constexpr float INITIAL_SPIN = 90.0f;
	constexpr float INITIAL_SWING = 40.0f;

	/** @brief Phase offset between neighbouring instances. */
	constexpr float PHASE_STEP = 0.8f;


	// --- Colours ---------------------------------------------------------------------------------
	const Color TEXT_COLOR{ 0xe8, 0xe8, 0xec, 255 };
	const Color LABEL_COLOR{ 0xc8, 0xc8, 0xd0, 255 };
	const Color MUTED_COLOR{ 0x9a, 0x9a, 0xa4, 255 };
	const Color DIM_COLOR{ 0x6a, 0x6a, 0x74, 255 };
	const Color ACCENT_COLOR{ 0xe0, 0xa0, 0x30, 255 };

	const Color SHEET_COLOR{ 0x0e, 0x0f, 0x13, 255 };
	const Color GRID_COLOR{ 0x16, 0x18, 0x1e, 255 };
	const Color GRID_MAJOR_COLOR{ 0x20, 0x23, 0x2c, 255 };
	const Color EDGE_COLOR{ 0x33, 0x33, 0x3d, 255 };
	const Color AXIS_COLOR{ 0x3c, 0x40, 0x4c, 255 };


	void PutPixel(std::vector<uint8_t>& pixels, int width, int x, int y, const Color& color)
	{
		auto offset = static_cast<size_t>(y * width + x) * 4;

		pixels[offset + 0] = color.r;
		pixels[offset + 1] = color.g;
		pixels[offset + 2] = color.b;
		pixels[offset + 3] = color.a;
	}

	/**
	 * @brief The sheet: a grid measured out from its centre, a dashed centre line the instances swing
	 * about, a hairline edge, and accent brackets in the corners like the ones in the engine's mark.
	 */
	std::vector<uint8_t> BuildSheetPixels(int width, int height)
	{
		std::vector<uint8_t> pixels(static_cast<size_t>(width) * static_cast<size_t>(height) * 4);

		auto centerX = width / 2;
		auto centerY = height / 2;

		for (auto y = 0; y < height; ++y)
		{
			for (auto x = 0; x < width; ++x)
			{
				auto fromX = std::abs(x - centerX);
				auto fromY = std::abs(y - centerY);

				auto onLine = fromX % GRID_CELL == 0 || fromY % GRID_CELL == 0;
				auto onMajor = fromX % (GRID_CELL * GRID_MAJOR_EVERY) == 0 || fromY % (GRID_CELL * GRID_MAJOR_EVERY) == 0;

				auto color = onMajor ? GRID_MAJOR_COLOR : onLine ? GRID_COLOR : SHEET_COLOR;

				if (y == centerY && fromX % 12 < 6)
					color = AXIS_COLOR;

				auto edgeX = std::min(x, width - 1 - x);
				auto edgeY = std::min(y, height - 1 - y);

				if (edgeX == 0 || edgeY == 0)
					color = EDGE_COLOR;

				if ((edgeX < BRACKET_LENGTH && edgeY < BRACKET_THICKNESS) || (edgeY < BRACKET_LENGTH && edgeX < BRACKET_THICKNESS))
					color = ACCENT_COLOR;

				PutPixel(pixels, width, x, y, color);
			}
		}

		return pixels;
	}

	/** @brief One line of text placed in canvas units from its parent's top-left corner. */
	ComponentHandle<Text> CreateCaption(
		const ObjectHandle<GameObject>& parent,
		const std::string& value,
		const Vector2F& position,
		const Vector2F& size,
		float fontSize,
		const Color& color,
		TextAlignment alignment)
	{
		auto captionObject = GameObject::Instantiate<GameObject>();
		captionObject->SetParent(parent);

		auto rect = captionObject->AddComponent<RectTransform>();
		rect->SetAnchorPreset(UIAnchor::TOP_LEFT);
		rect->SetAnchoredPosition(position);
		rect->SetSizeDelta(size);

		auto text = captionObject->AddComponent<Text>();
		text->SetText(value);
		text->SetFontSize(fontSize);
		text->SetColor(color);
		text->SetAlignment(alignment);
		text->SetWordWrap(false);

		return text;
	}

	std::string FormatDecimal(float value, int places)
	{
		char buffer[32];
		std::snprintf(buffer, sizeof(buffer), "%.*f", places, value);

		return buffer;
	}
}


void BlueprintShowcaseScene::LayOutSheet(const Vector2I& referenceResolution)
{
	auto target = SceneManager::GetCoreContext().renderer->GetResolutionTarget();
	auto targetWidth = static_cast<float>(target.x);
	auto targetHeight = static_cast<float>(target.y);

	// The canvas has not been initialised yet, so this works out the scale factor it will arrive at.
	uiScale = std::sqrt(
		(targetWidth / static_cast<float>(referenceResolution.x))
		* (targetHeight / static_cast<float>(referenceResolution.y)));

	// Whole pixels and even sides, so the sheet is sampled 1:1 and its hairlines stay one pixel wide.
	sheetTopLeft = Vector2F(std::round(SCREEN_MARGIN * uiScale), std::round(SCREEN_MARGIN * uiScale));

	sheetSize = Vector2I(
		2 * static_cast<int>(std::round((targetWidth - (SCREEN_MARGIN * 2.0f + SIDEBAR_WIDTH) * uiScale - sheetTopLeft.x) * 0.5f)),
		2 * static_cast<int>(std::round((targetHeight - SCREEN_MARGIN * uiScale - sheetTopLeft.y) * 0.5f)));

	// World (0, 0) is the middle of the screen.
	sheetCenter = Vector2F(
		sheetTopLeft.x + static_cast<float>(sheetSize.x) * 0.5f - targetWidth * 0.5f,
		sheetTopLeft.y + static_cast<float>(sheetSize.y) * 0.5f - targetHeight * 0.5f);

	instanceSpacing = std::min(MAX_INSTANCE_SPACING, static_cast<float>(sheetSize.x) / SHEET_SPACINGS);
}

void BlueprintShowcaseScene::CreateSheet()
{
	auto* textureManager = SceneManager::GetCoreContext().textureManager;

	if (textureManager == nullptr)
		return;

	auto sheetObject = GameObject::Instantiate<GameObject>();
	sheetObject->GetTransform()->SetWorldPosition(sheetCenter);

	auto sprite = sheetObject->AddComponent<SpriteRenderer>(
		textureManager->RegisterGeneratedTexture(BuildSheetPixels(sheetSize.x, sheetSize.y), sheetSize));
	sprite->SetDrawSize(sheetSize);
	sprite->SetSortOrder(sprite->GetSortOrder() - 10);
}

void BlueprintShowcaseScene::CreateSheetCaptions(const ObjectHandle<GameObject>& canvasObject)
{
	auto left = sheetTopLeft.x / uiScale + CAPTION_INSET;
	auto top = sheetTopLeft.y / uiScale + CAPTION_INSET;
	auto width = static_cast<float>(sheetSize.x) / uiScale - CAPTION_INSET * 2.0f;
	auto bottom = (sheetTopLeft.y + static_cast<float>(sheetSize.y)) / uiScale - CAPTION_INSET;

	CreateCaption(canvasObject, "ExampleBlueprint", { left, top }, { 360.0f, 26.0f }, 22.0f, TEXT_COLOR, TextAlignment::LEFT);
	CreateCaption(canvasObject, "One type, instantiated at run time", { left, top + 30.0f }, { 420.0f, 20.0f }, 15.0f, MUTED_COLOR, TextAlignment::LEFT);

	countText = CreateCaption(canvasObject, "", { left + width - 240.0f, top }, { 240.0f, 26.0f }, 22.0f, ACCENT_COLOR, TextAlignment::RIGHT);
	CreateCaption(canvasObject, "instances on the sheet", { left + width - 240.0f, top + 30.0f }, { 240.0f, 20.0f }, 15.0f, MUTED_COLOR, TextAlignment::RIGHT);

	CreateCaption(canvasObject, "Each rail marks how far its instance swings. Phase keeps them out of step.",
		{ left, bottom - 18.0f }, { width, 18.0f }, 14.0f, DIM_COLOR, TextAlignment::LEFT);
}

void BlueprintShowcaseScene::CreateStations(const ObjectHandle<GameObject>& canvasObject)
{
	// Spawned unplaced: where each one belongs depends on how many are on the sheet, and
	// ApplyInstanceCount is the one place that works that out.
	for (size_t i = 0; i < MAX_INSTANCES; ++i)
	{
		stations.push_back(GameObject::Instantiate<SwingStationBlueprint>(
			canvasObject,
			"#" + std::to_string(i + 1),
			PHASE_STEP * static_cast<float>(i),
			uiScale));
	}
}

template <typename ApplyFn>
void BlueprintShowcaseScene::ForEachInstance(ApplyFn&& apply)
{
	for (const auto& station : stations)
	{
		if (station != nullptr)
		{
			apply(station->GetInstance());
		}
	}
}

void BlueprintShowcaseScene::CreateSection(const std::string& heading)
{
	auto spacerObject = GameObject::Instantiate<GameObject>();
	spacerObject->SetParent(sidebar);
	spacerObject->AddComponent<RectTransform>()->SetSizeDelta({ CONTENT_WIDTH, SECTION_SPACER });

	auto headingObject = GameObject::Instantiate<GameObject>();
	headingObject->SetParent(sidebar);
	headingObject->AddComponent<RectTransform>()->SetSizeDelta({ CONTENT_WIDTH, HEADING_HEIGHT });
	headingObject->GetComponent<RectTransform>()->AddClass("card-heading");

	auto headingText = headingObject->AddComponent<Text>();
	headingText->SetText(heading);
	headingText->SetFontSize(14.0f);
	headingText->SetColor(MUTED_COLOR);
	headingText->SetAlignment(TextAlignment::LEFT);
	headingText->SetWordWrap(false);
}

ComponentHandle<Text> BlueprintShowcaseScene::CreateComponentEntry(const std::string& name, const std::string& value)
{
	auto entryObject = GameObject::Instantiate<GameObject>();
	entryObject->SetParent(sidebar);

	auto entryRect = entryObject->AddComponent<RectTransform>();
	entryRect->SetSizeDelta({ CONTENT_WIDTH, ENTRY_HEIGHT });
	entryRect->AddClass("component-entry");
	entryRect->AddClass("row");

	entryObject->AddComponent<Image>();

	entryObject->AddComponent<HorizontalLayoutGroup>()->SetPadding(
		LayoutPadding{ .left = ENTRY_PADDING, .right = ENTRY_PADDING });

	auto addText = [&entryObject](const std::string& content, float width, float fontSize, const Color& color, TextAlignment alignment)
	{
		auto textObject = GameObject::Instantiate<GameObject>();
		textObject->SetParent(entryObject);
		textObject->AddComponent<RectTransform>()->SetSizeDelta({ width, ENTRY_TEXT_HEIGHT });

		auto text = textObject->AddComponent<Text>();
		text->SetText(content);
		text->SetFontSize(fontSize);
		text->SetColor(color);
		text->SetAlignment(alignment);
		text->SetWordWrap(false);

		return text;
	};

	addText(name, ENTRY_NAME_WIDTH, 16.0f, TEXT_COLOR, TextAlignment::LEFT);

	return addText(value, ENTRY_VALUE_WIDTH, 14.0f, MUTED_COLOR, TextAlignment::RIGHT);
}

ObjectHandle<GameObject> BlueprintShowcaseScene::CreateRow(const std::string& label)
{
	auto rowObject = GameObject::Instantiate<GameObject>();
	rowObject->SetParent(sidebar);
	rowObject->AddComponent<RectTransform>()->SetSizeDelta({ CONTENT_WIDTH, ROW_HEIGHT });
	rowObject->AddComponent<HorizontalLayoutGroup>()->SetSpacing(ROW_GAP);
	rowObject->GetComponent<RectTransform>()->AddClass("row");

	auto labelObject = GameObject::Instantiate<GameObject>();
	labelObject->SetParent(rowObject);

	// Keep the label's rect smaller than the row so the row's alignment centres it with the control.
	labelObject->AddComponent<RectTransform>()->SetSizeDelta({ LABEL_WIDTH, ROW_HEIGHT * 0.6f });

	auto labelText = labelObject->AddComponent<Text>();
	labelText->SetText(label);
	labelText->SetFontSize(16.0f);
	labelText->SetColor(LABEL_COLOR);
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
		Vector2F(CONTROL_WIDTH, SLIDER_HEIGHT),
		minValue,
		maxValue,
		initialValue);
	sliderObject->SetParent(row);

	sliderObject->SetValueSuffix(suffix);

	auto slider = sliderObject->GetSlider();
	slider->OnValueChanged.AddHandle(slider, apply);

	// Apply the initial value to keep the scene state in sync with the control.
	apply(initialValue);
}

float BlueprintShowcaseScene::StationX(size_t index) const
{
	auto firstX = sheetCenter.x - instanceSpacing * (static_cast<float>(instanceCount) - 1.0f) * 0.5f;

	return std::round(firstX + instanceSpacing * static_cast<float>(index));
}

void BlueprintShowcaseScene::ApplyInstanceCount(int count)
{
	instanceCount = count;

	// Re-centre the active stations whenever the quantity changes.
	for (size_t i = 0; i < stations.size(); ++i)
	{
		if (stations[i] == nullptr)
			continue;

		auto isOnStage = static_cast<int>(i) < count;

		stations[i]->SetActive(isOnStage);

		if (isOnStage)
		{
			stations[i]->GetTransform()->SetWorldPosition({ StationX(i), sheetCenter.y });
		}
	}

	RefreshReadouts();
}

void BlueprintShowcaseScene::ApplySpin()
{
	auto speed = spinReversed ? -spinSpeed : spinSpeed;

	ForEachInstance([speed](const ObjectHandle<ExampleBlueprint>& instance)
	{
		instance->GetMotion()->SetRotationSpeed(speed);
	});

	RefreshReadouts();
}

void BlueprintShowcaseScene::RefreshReadouts()
{
	if (countText != nullptr)
	{
		countText->SetText(std::to_string(instanceCount) + " / " + std::to_string(MAX_INSTANCES));
	}

	// Read back from an instance, which every control applies to alike
	if (stations.empty() || stations.front() == nullptr || transformText == nullptr || motionText == nullptr)
		return;

	auto instance = stations.front()->GetInstance();
	auto motion = instance->GetMotion();

	transformText->SetText("scale " + FormatDecimal(instance->GetTransform()->GetWorldScale().x, 2));

	motionText->SetText(
		std::to_string(std::lround(motion->GetRotationSpeed())) + " deg/s, swing "
		+ std::to_string(std::lround(motion->GetAmplitude())));
}

void BlueprintShowcaseScene::CreateSidebar(const ObjectHandle<GameObject>& canvasObject, float height)
{
	sidebar = GameObject::Instantiate<GameObject>();
	sidebar->SetParent(canvasObject);

	auto sidebarRect = sidebar->AddComponent<RectTransform>();
	sidebarRect->SetAnchorPreset(UIAnchor::TOP_RIGHT);
	sidebarRect->SetAnchoredPosition(Vector2F(-SCREEN_MARGIN, SCREEN_MARGIN));
	sidebarRect->SetSizeDelta(Vector2F(SIDEBAR_WIDTH, height));
	sidebarRect->AddClass("card");
	sidebarRect->AddClass("sidebar");
	sidebarRect->AddClass("blueprint-sidebar");

	sidebar->AddComponent<Image>();

	auto layout = sidebar->AddComponent<VerticalLayoutGroup>();
	layout->SetSpacing(ITEM_SPACING);
	layout->SetPadding(LayoutPadding{ SIDEBAR_PADDING, SIDEBAR_PADDING, SIDEBAR_PADDING, SIDEBAR_PADDING });

	// --- Header ---
	auto titleObject = GameObject::Instantiate<GameObject>();
	titleObject->SetParent(sidebar);
	titleObject->AddComponent<RectTransform>()->SetSizeDelta({ CONTENT_WIDTH, TITLE_HEIGHT });
	titleObject->GetComponent<RectTransform>()->AddClass("title");

	auto titleText = titleObject->AddComponent<Text>();
	titleText->SetText("Blueprints");
	titleText->SetFontSize(40.0f);
	titleText->SetAlignment(TextAlignment::LEFT);
	titleText->SetWordWrap(false);

	auto descriptionObject = GameObject::Instantiate<GameObject>();
	descriptionObject->SetParent(sidebar);
	descriptionObject->AddComponent<RectTransform>()->SetSizeDelta({ CONTENT_WIDTH, 100.0f });
	descriptionObject->AddComponent<ContentSizeFitter>()->SetVerticalFit(SizeFitMode::FIT_CONTENT);

	auto descriptionText = descriptionObject->AddComponent<Text>();
	descriptionText->SetText(
		"A blueprint bundles components into a reusable, prefab-like GameObject type. "
		"The controls below are blueprints too, and they drive the ones on stage.");
	descriptionText->SetFontSize(16.0f);
	descriptionText->SetColor(MUTED_COLOR);
	descriptionText->SetAlignment(TextAlignment::LEFT);

	// --- Controls ---
	CreateSection("Live controls");

	// Quantity: a handful of whole numbers, which is a list to pick from rather than a range to slide.
	auto quantityRow = CreateRow("Quantity");

	auto quantityObject = GameObject::Instantiate<GameObject>();
	quantityObject->SetParent(quantityRow);
	quantityObject->AddComponent<RectTransform>()->SetSizeDelta({ CONTROL_WIDTH, ROW_HEIGHT });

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

		RefreshReadouts();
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
	reverseObject->AddComponent<RectTransform>()->SetSizeDelta({ TOGGLE_SIZE, TOGGLE_SIZE });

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

		RefreshReadouts();
	});

	// --- Composition: what one instance is made of, following the controls above ---
	CreateSection("Composition of one instance");

	transformText = CreateComponentEntry("Transform", "");
	CreateComponentEntry("SpriteRenderer", "Window_Icon.png");
	motionText = CreateComponentEntry("ExampleComponent", "");

	RefreshReadouts();

	// --- Back, on the sidebar's bottom edge ---
	auto backButtonObj = GameObject::Instantiate<ButtonBlueprint>(
		"Back",
		UIAnchor::BOTTOM_RIGHT,
		Vector2F(-CONTENT_INSET, -CONTENT_INSET),
		Vector2F(CONTENT_WIDTH, BACK_BUTTON_HEIGHT));
	backButtonObj->SetParent(canvasObject);

	auto backButton = backButtonObj->GetButton();
	backButton->OnClick.AddHandle(backButton, []() { SceneManager::LoadScene<ExampleScene>(); });

	// Required for controller/keyboard navigation.
	canvasObject->AddComponent<PlayerInput>("Player1");

	auto navigator = canvasObject->AddComponent<UINavigator>();

	// Start navigation on the first control.
	navigator->SetFirstSelected(quantityDropdown);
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
	canvas->LoadStyleSheet(std::string(Constants::Paths::Files::BLUEPRINT_STYLESHEET));

	LayOutSheet(canvas->GetReferenceResolution());

	CreateSheet();
	CreateSheetCaptions(canvasObject);
	CreateStations(canvasObject);

	auto targetHeight = static_cast<float>(SceneManager::GetCoreContext().renderer->GetResolutionTarget().y);

	CreateSidebar(canvasObject, targetHeight / uiScale - SCREEN_MARGIN * 2.0f);
}
