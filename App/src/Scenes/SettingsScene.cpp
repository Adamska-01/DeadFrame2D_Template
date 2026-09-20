#include "Constants/Paths/AppPaths.h"
#include "Data/PlayerSettingsIO.h"
#include "Scenes/ExampleScene.h"
#include "Scenes/SettingsScene.h"
#include <Constants/CommonColors.h>
#include <Core/Context/Systems/Graphics/TextureManager.h>
#include <Core/Context/Systems/Rendering/Renderer.h>
#include <Core/Math/Color.h>
#include <Core/Math/Vector2.h>
#include <Data/Components/UI/Layout/UIAnchor.h>
#include <Engine/Blueprints/UI/ButtonBlueprint.h>
#include <Engine/Blueprints/UI/SliderBlueprint.h>
#include <Engine/Blueprints/UI/TextBlueprint.h>
#include <Engine/ECS/Component/Input/PlayerInput.h>
#include <Engine/ECS/Component/Rendering/Camera/Camera.h>
#include <Engine/ECS/Component/UI/Canvas.h>
#include <Engine/ECS/Component/UI/Image.h>
#include <Engine/ECS/Component/UI/RectTransform.h>
#include <Engine/ECS/Component/UI/Layout/HorizontalLayoutGroup.h>
#include <Engine/ECS/Component/UI/Layout/VerticalLayoutGroup.h>
#include <Engine/ECS/Component/UI/UINavigator.h>
#include <Engine/ECS/System/Scene/SceneManager.h>
#include <algorithm>
#include <cstdint>
#include <string>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Data;
using namespace DF2D::Constants;


namespace
{
	// Layout is based on the renderer's fixed design resolution (1280x720).
	constexpr float PANEL_WIDTH = 720.0f;
	constexpr float PANEL_HEIGHT = 400.0f;
	constexpr float PADDING = 24.0f;
	constexpr float SIDEBAR_WIDTH = 170.0f;
	constexpr float BODY_SPACING = 55.0f;

	constexpr float CONTENT_WIDTH = PANEL_WIDTH - PADDING * 2.0f - SIDEBAR_WIDTH - BODY_SPACING;
	constexpr float CONTENT_HEIGHT = PANEL_HEIGHT - PADDING * 2.0f;

	// 40dp, not less: border-box eats padding/border out of this height, and 36dp only left ~20dp for text.
	constexpr float ROW_HEIGHT = 40.0f;
	constexpr float LABEL_WIDTH = 160.0f;
	constexpr float CONTROL_WIDTH = CONTENT_WIDTH - LABEL_WIDTH - 16.0f;

	constexpr float TAB_BUTTON_HEIGHT = 40.0f;
	// Zero: each tab button's own bottom hairline (settings.rcss) is the only divider between rows.
	constexpr float TAB_SPACING = 0.0f;

	// Zero: `.row`'s own padding (settings.rcss) is the only spacing between rows. Splitting it
	// between padding and this used to leave the two hairlines uneven distances from the control.
	constexpr float ROW_SPACING = 0.0f;

	// Status line: this amber is the theme's one accent colour, reserved for "you have unsaved
	// changes" -- everything else in this scene is grayscale (see settings.rcss's header).
	const Color STATUS_UNSAVED_COLOR{ 0xe0, 0xa0, 0x30, 255 };

	// Volume slider tick row: see GenerateVolumeTickTextures. Tuned by eye, not derived from anything.
	constexpr int TICK_COUNT = 26;
	constexpr float TICK_WIDTH = 3.0f;
	constexpr float TICK_HEIGHT_UNFILLED = 6.0f;
	constexpr float TICK_HEIGHT_FILLED = 16.0f;

	/**
	 * @brief Renders TICK_COUNT evenly-spaced bars, `tickHeight` tall, into an RGBA8 buffer.
	 *
	 * White, not a real colour: these are alpha masks, tinted per-tier by SliderBlueprint itself at
	 * draw time, so the same pixels serve every interaction tier.
	 */
	std::vector<uint8_t> BuildTickRowPixels(int width, int height, float tickHeight)
	{
		auto pixels = std::vector<uint8_t>(static_cast<size_t>(width) * static_cast<size_t>(height) * 4, 0);

		auto spacing = static_cast<float>(width) / static_cast<float>(TICK_COUNT);
		auto top = static_cast<int>((static_cast<float>(height) - tickHeight) * 0.5f);
		auto bottom = static_cast<int>(static_cast<float>(top) + tickHeight);

		for (auto tick = 0; tick < TICK_COUNT; ++tick)
		{
			auto left = static_cast<int>(static_cast<float>(tick) * spacing);
			auto right = MathUtils::Clamp(static_cast<float>(left) + TICK_WIDTH, 0.0f, static_cast<float>(width));

			for (auto y = std::max(top, 0); y < std::min(bottom, height); ++y)
			{
				for (auto x = left; x < static_cast<int>(right); ++x)
				{
					auto pixel = (static_cast<size_t>(y) * static_cast<size_t>(width) + static_cast<size_t>(x)) * 4;

					pixels[pixel + 0] = 255;
					pixels[pixel + 1] = 255;
					pixels[pixel + 2] = 255;
					pixels[pixel + 3] = 255;
				}
			}
		}

		return pixels;
	}
}


void SettingsScene::Save()
{
	PlayerSettingsIO::Save(settings);
	PlayerSettingsIO::Apply(SceneManager::GetCoreContext(), settings);

	if (statusText)
	{
		statusText->SetText("Settings saved.");
		statusText->SetColor(CommonColors::LIGHT_GRAY);
	}
}

void SettingsScene::MarkUnsaved()
{
	if (statusText)
	{
		statusText->SetText("Unsaved changes.");
		statusText->SetColor(STATUS_UNSAVED_COLOR);
	}
}

void SettingsScene::ResetToDefaults()
{
	settings = SettingsData{};

	if (masterVolumeSlider)
	{
		masterVolumeSlider->SetValue(settings.masterVolume * 100.0f);
	}
	if (musicVolumeSlider)
	{
		musicVolumeSlider->SetValue(settings.musicVolume * 100.0f);
	}
	if (sfxVolumeSlider)
	{
		sfxVolumeSlider->SetValue(settings.sfxVolume * 100.0f);
	}
	if (fullscreenToggle)
	{
		fullscreenToggle->SetIsOn(settings.fullscreen);
	}
	if (resolutionDropdown)
	{
		resolutionDropdown->SetSelectedIndex(IndexOfCurrentResolution());
	}
	if (playerNameField)
	{
		playerNameField->SetText(settings.playerName);
	}
	if (statusText)
	{
		statusText->SetText("Restored defaults (not saved yet).");
		statusText->SetColor(STATUS_UNSAVED_COLOR);
	}
}

int SettingsScene::IndexOfCurrentResolution() const
{
	for (size_t i = 0; i < availableResolutions.size(); ++i)
	{
		if (availableResolutions[i].x == settings.resolutionWidth && availableResolutions[i].y == settings.resolutionHeight)
			return static_cast<int>(i);
	}

	return 0;
}

void SettingsScene::SelectTab(Tab tab)
{
	for (size_t i = 0; i < TAB_COUNT; ++i)
	{
		auto isSelected = static_cast<Tab>(i) == tab;

		if (tabButtons[i])
			tabButtons[i]->SetClass("tab-active", isSelected);

		// Set directly, not via a class: each page's own VerticalLayoutGroup writes an inline
		// `display` when created, which beats a stylesheet class regardless of specificity.
		if (pages[i])
			pages[i]->GetComponent<RectTransform>()->SetStyleProperty(UIStyleProperty::DISPLAY, isSelected ? "block" : "none");
	}
}

template <typename BuildFn>
ObjectHandle<GameObject> SettingsScene::CreatePage(Tab tab, BuildFn&& build)
{
	auto page = GameObject::Instantiate<GameObject>();
	page->SetParent(panelObject);
	page->AddComponent<RectTransform>()->SetSizeDelta({ CONTENT_WIDTH, CONTENT_HEIGHT });
	page->AddComponent<VerticalLayoutGroup>()->SetSpacing(ROW_SPACING);

	build(page);

	pages[static_cast<size_t>(tab)] = page;

	return page;
}

void SettingsScene::BuildLanguagePage(const ObjectHandle<GameObject>& page)
{
	auto languageRow = CreateRow(page, "Language");
	auto languageObj = GameObject::Instantiate<GameObject>();
	languageObj->SetParent(languageRow);
	languageObj->AddComponent<RectTransform>()->SetSizeDelta({ CONTROL_WIDTH, ROW_HEIGHT });

	auto languageDropdown = languageObj->AddComponent<Dropdown>();
	languageDropdown->SetOptions({ "English", "French", "German" });
	languageDropdown->SetSelectedIndex(0);

	auto note = GameObject::Instantiate<TextBlueprint>(
		"Cosmetic only: this template has no localization system for it to switch.",
		16.0f,
		CommonColors::WHITE,
		UIAnchor::TOP_LEFT,
		Vector2F::Zero,
		Vector2F(CONTENT_WIDTH, ROW_HEIGHT * 1.6f));
	note->SetParent(page);

	// Flex children carry no margin (VerticalLayoutGroup owns spacing), so the gap above this note
	// comes from padding instead -- same trick `.row` uses.
	note->GetComponent<RectTransform>()->AddClass("settings-note");
}

void SettingsScene::BuildGamePage(const ObjectHandle<GameObject>& page)
{
	BuildPlaceholderPage(page, "No game-specific settings in this template -- there is no game here, just a showcase.");
}

void SettingsScene::BuildCameraPage(const ObjectHandle<GameObject>& page)
{
	BuildPlaceholderPage(page, "No camera settings in this template -- every demo scene uses one fixed camera.");
}

void SettingsScene::BuildScreenPage(const ObjectHandle<GameObject>& page)
{
	// Fullscreen: a checkbox carries no caption of its own, so the row's label stands in for it.
	auto fullscreenRow = CreateRow(page, "Fullscreen");
	auto fullscreenObj = GameObject::Instantiate<GameObject>();
	fullscreenObj->SetParent(fullscreenRow);
	fullscreenObj->AddComponent<RectTransform>()->SetSizeDelta({ 24.0f, 24.0f });
	fullscreenToggle = fullscreenObj->AddComponent<Toggle>();
	fullscreenToggle->SetIsOn(settings.fullscreen);
	fullscreenToggle->OnValueChanged.AddHandle(fullscreenToggle, [this](bool isOn)
	{
		settings.fullscreen = isOn;
		MarkUnsaved();
	});

	// Resolution: dropdown is index-based, but the save file stores actual pixel size -- availableResolutions
	// maps one back to the other.
	auto resolutionRow = CreateRow(page, "Resolution");
	auto resolutionObj = GameObject::Instantiate<GameObject>();
	resolutionObj->SetParent(resolutionRow);
	resolutionObj->AddComponent<RectTransform>()->SetSizeDelta({ CONTROL_WIDTH, ROW_HEIGHT });
	resolutionDropdown = resolutionObj->AddComponent<Dropdown>();

	availableResolutions = SceneManager::GetCoreContext().renderer->GetSupportedResolutions();

	// Falls back to the current resolution rather than an empty dropdown if the OS hasn't reported
	// its display modes yet.
	if (availableResolutions.empty())
		availableResolutions.push_back(SceneManager::GetCoreContext().renderer->GetResolutionTarget());

	std::vector<std::string> resolutionLabels;
	for (const auto& resolution : availableResolutions)
		resolutionLabels.push_back(std::to_string(resolution.x) + " x " + std::to_string(resolution.y));

	resolutionDropdown->SetOptions(resolutionLabels);
	resolutionDropdown->SetSelectedIndex(IndexOfCurrentResolution());
	resolutionDropdown->OnValueChanged.AddHandle(resolutionDropdown, [this](int index)
	{
		if (index < 0 || index >= static_cast<int>(availableResolutions.size()))
			return;

		settings.resolutionWidth = availableResolutions[index].x;
		settings.resolutionHeight = availableResolutions[index].y;
		MarkUnsaved();
	});
}

void SettingsScene::BuildSoundPage(const ObjectHandle<GameObject>& page)
{
	// Master / Music / SFX volume: three sliders, applied to the AudioManager on Save.
	auto masterRow = CreateRow(page, "Master Volume");
	masterVolumeSlider = CreateVolumeSlider(masterRow, settings.masterVolume * 100.0f);
	masterVolumeSlider->SetRange(0.0f, 100.0f);
	masterVolumeSlider->SetValue(settings.masterVolume * 100.0f);
	masterVolumeSlider->OnValueChanged.AddHandle(masterVolumeSlider, [this](float value)
	{
		settings.masterVolume = value / 100.0f;
		MarkUnsaved();
	});

	auto musicRow = CreateRow(page, "Music Volume");
	musicVolumeSlider = CreateVolumeSlider(musicRow, settings.musicVolume * 100.0f);
	musicVolumeSlider->SetRange(0.0f, 100.0f);
	musicVolumeSlider->SetValue(settings.musicVolume * 100.0f);
	musicVolumeSlider->OnValueChanged.AddHandle(musicVolumeSlider, [this](float value)
	{
		settings.musicVolume = value / 100.0f;
		MarkUnsaved();
	});

	auto sfxRow = CreateRow(page, "SFX Volume");
	sfxVolumeSlider = CreateVolumeSlider(sfxRow, settings.sfxVolume * 100.0f);
	sfxVolumeSlider->SetRange(0.0f, 100.0f);
	sfxVolumeSlider->SetValue(settings.sfxVolume * 100.0f);
	sfxVolumeSlider->OnValueChanged.AddHandle(sfxVolumeSlider, [this](float value)
	{
		settings.sfxVolume = value / 100.0f;
		MarkUnsaved();
	});
}

void SettingsScene::BuildOtherPage(const ObjectHandle<GameObject>& page)
{
	// Player name: a plain text field, saved and reloaded like every other setting here.
	auto nameRow = CreateRow(page, "Player Name");
	auto nameObj = GameObject::Instantiate<GameObject>();
	nameObj->SetParent(nameRow);
	nameObj->AddComponent<RectTransform>()->SetSizeDelta({ CONTROL_WIDTH, ROW_HEIGHT });
	playerNameField = nameObj->AddComponent<InputField>();
	playerNameField->SetPlaceholder("Player name");
	playerNameField->SetMaxLength(20);
	playerNameField->SetText(settings.playerName);
	playerNameField->OnValueChanged.AddHandle(playerNameField, [this](const std::string& value)
	{
		settings.playerName = value;
		MarkUnsaved();
	});

	auto note = GameObject::Instantiate<TextBlueprint>(
		"Anything that doesn't belong to a specific category lives here.",
		16.0f,
		CommonColors::WHITE,
		UIAnchor::TOP_LEFT,
		Vector2F::Zero,
		Vector2F(CONTENT_WIDTH, ROW_HEIGHT * 1.6f));
	note->SetParent(page);

	note->GetComponent<RectTransform>()->AddClass("settings-note");
}

void SettingsScene::BuildPlaceholderPage(const ObjectHandle<GameObject>& page, const std::string& message)
{
	auto text = GameObject::Instantiate<TextBlueprint>(
		message,
		18.0f,
		CommonColors::WHITE,
		UIAnchor::TOP_LEFT,
		Vector2F::Zero,
		Vector2F(CONTENT_WIDTH, ROW_HEIGHT * 2.2f));
	text->SetParent(page);
}

ObjectHandle<GameObject> SettingsScene::CreateTabButton(const ObjectHandle<GameObject>& parent, const std::string& text, Tab tab)
{
	auto buttonObject = GameObject::Instantiate<GameObject>();
	buttonObject->SetParent(parent);
	buttonObject->AddComponent<RectTransform>()->SetSizeDelta({ SIDEBAR_WIDTH, TAB_BUTTON_HEIGHT });

	auto button = buttonObject->AddComponent<Button>();
	button->SetText(text);
	button->AddClass("tab-button");
	button->OnClick.AddHandle(button, [this, tab]() { SelectTab(tab); });

	tabButtons[static_cast<size_t>(tab)] = button;

	return buttonObject;
}

ObjectHandle<GameObject> SettingsScene::CreateRow(const ObjectHandle<GameObject>& parent, const std::string& label)
{
	auto rowObject = GameObject::Instantiate<GameObject>();
	rowObject->SetParent(parent);
	rowObject->AddComponent<RectTransform>()->SetSizeDelta({ CONTENT_WIDTH, ROW_HEIGHT });
	rowObject->AddComponent<HorizontalLayoutGroup>()->SetSpacing(16.0f);
	rowObject->GetComponent<RectTransform>()->AddClass("row");

	auto labelObject = GameObject::Instantiate<GameObject>();
	labelObject->SetParent(rowObject);

	// Sized to the text, not the row: `.row`'s align-items:center only centers a flex child that is
	// shorter than the row, the same way it already centers the fullscreen checkbox.
	auto labelRect = labelObject->AddComponent<RectTransform>();
	labelRect->SetSizeDelta({ LABEL_WIDTH, ROW_HEIGHT / 2 });
	labelRect->AddClass("row-label");

	auto labelText = labelObject->AddComponent<Text>();
	labelText->SetText(label);
	labelText->SetFontSize(18.0f);
	labelText->SetAlignment(TextAlignment::LEFT);
	// A wrapped label grows the row taller than ROW_HEIGHT, throwing every row after it out of
	// alignment with its control -- one line, however long, keeps every row the same height.
	labelText->SetWordWrap(false);

	return rowObject;
}

void SettingsScene::GenerateVolumeTickTextures()
{
	auto* textureManager = SceneManager::GetCoreContext().textureManager;

	if (textureManager == nullptr)
		return;

	auto width = static_cast<int>(CONTROL_WIDTH);
	auto height = static_cast<int>(ROW_HEIGHT);

	auto unfilledPixels = BuildTickRowPixels(width, height, TICK_HEIGHT_UNFILLED);
	auto filledPixels = BuildTickRowPixels(width, height, TICK_HEIGHT_FILLED);

	tickUnfilledTexturePath = textureManager->RegisterGeneratedTexture(unfilledPixels, Vector2I(width, height));
	tickFilledTexturePath = textureManager->RegisterGeneratedTexture(filledPixels, Vector2I(width, height));
}

ComponentHandle<Slider> SettingsScene::CreateVolumeSlider(const ObjectHandle<GameObject>& row, float initialPercent)
{
	auto blueprint = GameObject::Instantiate<SliderBlueprint>(
		Vector2F(CONTROL_WIDTH, ROW_HEIGHT),
		tickUnfilledTexturePath,
		tickFilledTexturePath,
		0.0f, 100.0f,
		initialPercent,
		navigatorHandle);
	blueprint->SetParent(row);

	volumeSliders.push_back(blueprint);

	return blueprint->GetSlider();
}


void SettingsScene::Enter()
{
	auto hadSavedFile = PlayerSettingsIO::HasSaveFile();
	settings = PlayerSettingsIO::Load();
	PlayerSettingsIO::Apply(SceneManager::GetCoreContext(), settings);

	// Before any page is built: CreateVolumeSlider (from BuildSoundPage) needs both texture paths
	// already filled in.
	GenerateVolumeTickTextures();

	// Camera (without one, nothing will render!)
	auto cameraObj = GameObject::Instantiate<GameObject>();
	cameraObj->AddComponent<Camera>();

	// Canvas
	auto canvasObject = GameObject::Instantiate<GameObject>();
	auto canvas = canvasObject->AddComponent<Canvas>();
	canvas->LoadStyleSheet(std::string(Constants::Paths::Files::THEME_STYLESHEET));
	canvas->LoadStyleSheet(std::string(Constants::Paths::Files::SETTINGS_STYLESHEET));

	auto titleObject = GameObject::Instantiate<TextBlueprint>(
		"Settings",
		36.0f,
		CommonColors::WHITE,
		UIAnchor::TOP_CENTER,
		Vector2F(0.0f, 20.0f),
		Vector2F(500.0f, 48.0f));
	titleObject->SetParent(canvasObject);
	titleObject->GetComponent<RectTransform>()->AddClass("title");

	// Pulled up from dead centre so the status line and Save/Reset/Back have room below it.
	panelObject = GameObject::Instantiate<GameObject>();
	panelObject->SetParent(canvasObject);

	auto panelRect = panelObject->AddComponent<RectTransform>();
	panelRect->SetAnchorPreset(UIAnchor::CENTER);
	panelRect->SetAnchoredPosition(Vector2F(0.0f, -40.0f));
	panelRect->SetSizeDelta(Vector2F(PANEL_WIDTH, PANEL_HEIGHT));

	panelObject->AddComponent<Image>();
	panelRect->AddClass("panel");
	panelRect->AddClass("panel-enter");

	auto bodyLayout = panelObject->AddComponent<HorizontalLayoutGroup>();
	bodyLayout->SetSpacing(BODY_SPACING);
	bodyLayout->SetPadding(LayoutPadding{ PADDING, PADDING, PADDING, PADDING });

	auto sidebarObject = GameObject::Instantiate<GameObject>();
	sidebarObject->SetParent(panelObject);
	sidebarObject->AddComponent<RectTransform>()->SetSizeDelta({ SIDEBAR_WIDTH, CONTENT_HEIGHT });
	sidebarObject->AddComponent<VerticalLayoutGroup>()->SetSpacing(TAB_SPACING);

	CreateTabButton(sidebarObject, "Language", Tab::LANGUAGE);
	CreateTabButton(sidebarObject, "Game", Tab::GAME);
	CreateTabButton(sidebarObject, "Camera", Tab::CAMERA);
	CreateTabButton(sidebarObject, "Screen", Tab::SCREEN);
	CreateTabButton(sidebarObject, "Sound", Tab::SOUND);
	CreateTabButton(sidebarObject, "Other", Tab::OTHER);

	// All pages built now, not lazily (see class comment) -- first SelectTab happens later, in Update.
	CreatePage(Tab::LANGUAGE, [this](const ObjectHandle<GameObject>& page) { BuildLanguagePage(page); });
	CreatePage(Tab::GAME, [this](const ObjectHandle<GameObject>& page) { BuildGamePage(page); });
	CreatePage(Tab::CAMERA, [this](const ObjectHandle<GameObject>& page) { BuildCameraPage(page); });
	CreatePage(Tab::SCREEN, [this](const ObjectHandle<GameObject>& page) { BuildScreenPage(page); });
	CreatePage(Tab::SOUND, [this](const ObjectHandle<GameObject>& page) { BuildSoundPage(page); });
	CreatePage(Tab::OTHER, [this](const ObjectHandle<GameObject>& page) { BuildOtherPage(page); });

	// Outside the panel so it survives tab switches instead of tearing down with the open page.
	auto statusObject = GameObject::Instantiate<TextBlueprint>(
		hadSavedFile ? "Loaded saved settings." : "No saved settings yet, showing defaults.",
		16.0f,
		CommonColors::LIGHT_GRAY,
		UIAnchor::BOTTOM_CENTER,
		Vector2F(0.0f, -100.0f),
		Vector2F(560.0f, 24.0f));
	statusObject->SetParent(canvasObject);
	statusText = statusObject->GetText();

	// Save / Reset / Back.
	const auto BOTTOM_BUTTON_SIZE = Vector2F(180.0f, 52.0f);

	auto saveButtonObj = GameObject::Instantiate<ButtonBlueprint>("Save", UIAnchor::BOTTOM_CENTER, Vector2F(-180.0f, -40.0f), BOTTOM_BUTTON_SIZE);
	saveButtonObj->SetParent(canvasObject);
	saveButtonObj->GetComponent<RectTransform>()->AddClass("cta");

	auto saveButton = saveButtonObj->GetButton();
	saveButton->OnClick.AddHandle(saveButton, [this]() { Save(); });

	auto resetButtonObj = GameObject::Instantiate<ButtonBlueprint>("Reset", UIAnchor::BOTTOM_CENTER, Vector2F(0.0f, -40.0f), BOTTOM_BUTTON_SIZE);
	resetButtonObj->SetParent(canvasObject);

	auto resetButton = resetButtonObj->GetButton();
	resetButton->OnClick.AddHandle(resetButton, [this]() { ResetToDefaults(); });

	auto backButtonObj = GameObject::Instantiate<ButtonBlueprint>("Back", UIAnchor::BOTTOM_CENTER, Vector2F(180.0f, -40.0f), BOTTOM_BUTTON_SIZE);
	backButtonObj->SetParent(canvasObject);

	auto backButton = backButtonObj->GetButton();
	backButton->OnClick.AddHandle(backButton, []() { SceneManager::LoadScene<ExampleScene>(); });

	// A controller needs a navigator to reach the UI at all; the keyboard already gets there on its own.
	canvasObject->AddComponent<PlayerInput>("Player1");

	auto navigator = canvasObject->AddComponent<UINavigator>();
	navigator->SetFirstSelected(tabButtons[static_cast<size_t>(Tab::LANGUAGE)]);
	navigatorHandle = navigator;

	// ExitEditing is a no-op unless that particular slider is the one currently editing, so this can
	// just ask all of them rather than tracking which one.
	navigator->OnCancel.AddHandle(navigator, [this]()
	{
		for (const auto& slider : volumeSliders)
		{
			if (slider)
				slider->ExitEditing();
		}
	});
}

void SettingsScene::Update(float deltaTime)
{
	Scene::Update(deltaTime);

	if (!initialTabSelected)
	{
		initialTabSelected = true;

		SelectTab(Tab::LANGUAGE);
	}
}