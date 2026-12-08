#include "Constants/Paths/AppPaths.h"
#include "Data/PlayerSettingsIO.h"
#include "Scenes/ExampleScene.h"
#include "Scenes/SettingsScene.h"
#include <Constants/CommonColors.h>
#include <Core/Context/Systems/Rendering/Renderer.h>
#include <Core/Math/Color.h>
#include <Core/Math/Vector2.h>
#include <Data/Components/UI/Layout/UIAnchor.h>
#include <Engine/Blueprints/UI/ButtonBlueprint.h>
#include <Engine/Blueprints/UI/SliderBlueprint.h>
#include <Engine/ECS/Component/Input/PlayerInput.h>
#include <Engine/ECS/Component/Rendering/Camera/Camera.h>
#include <Engine/ECS/Component/UI/Canvas.h>
#include <Engine/ECS/Component/UI/Image.h>
#include <Engine/ECS/Component/UI/RectTransform.h>
#include <Engine/ECS/Component/UI/Layout/HorizontalLayoutGroup.h>
#include <Engine/ECS/Component/UI/Layout/VerticalLayoutGroup.h>
#include <Engine/ECS/Component/UI/UINavigator.h>
#include <Engine/ECS/System/Scene/SceneManager.h>
#include <string>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Data;
using namespace DF2D::Constants;


namespace
{
	// Everything is in canvas units (dp), which scale with the render target, and on one grid: a title,
	// then two cards side by side, then a footer. One gap (GRID_GAP) separates all three bands and the
	// two columns, so the page reads as one block instead of four things dropped on a screen.

	constexpr float SHELL_WIDTH = 1280.0f;

	constexpr float GRID_GAP = 32.0f;

	/** @brief The `.card` hairline. Cards are border-box, so it comes out of their stated size. */
	constexpr float CARD_BORDER = 1.0f;


	// --- Title ---
	/** @brief Shorter than the 44dp text's own line: the glyphs sit high in it, so the visible gap below matches the others. */
	constexpr float TITLE_HEIGHT = 48.0f;
	constexpr float TITLE_FONT_SIZE = 44.0f;


	// --- Category card ---
	constexpr float SIDEBAR_WIDTH = 320.0f;
	constexpr float SIDEBAR_PADDING = 16.0f;

	constexpr float TAB_HEIGHT = 56.0f;
	constexpr float TAB_SPACING = 6.0f;

	constexpr float TAB_WIDTH = SIDEBAR_WIDTH - (SIDEBAR_PADDING + CARD_BORDER) * 2.0f;

	/** @brief Set on its own, not from the tabs, so the cards can be tall without the tabs stretching. */
	constexpr float BODY_HEIGHT = 600.0f;


	// --- Content card ---
	constexpr float CONTENT_CARD_WIDTH = SHELL_WIDTH - SIDEBAR_WIDTH - GRID_GAP;
	constexpr float CONTENT_PADDING = 40.0f;

	constexpr float PAGE_WIDTH = CONTENT_CARD_WIDTH - (CONTENT_PADDING + CARD_BORDER) * 2.0f;
	constexpr float PAGE_HEIGHT = BODY_HEIGHT - (CONTENT_PADDING + CARD_BORDER) * 2.0f;

	constexpr float PAGE_SPACING = 20.0f;
	constexpr float HEADING_HEIGHT = 28.0f;


	// --- Rows ---
	constexpr float ROW_HEIGHT = 80.0f;
	constexpr float ROW_GAP = 32.0f;

	constexpr float LABEL_WIDTH = 380.0f;
	constexpr float LABEL_HEIGHT = 44.0f;
	constexpr float LABEL_NAME_HEIGHT = 22.0f;
	constexpr float LABEL_DESCRIPTION_HEIGHT = 20.0f;

	// SliderBlueprint hangs its number off the right of the bar: a 12dp gap, then a 56dp column. Every
	// control, whatever it is, is as wide as the bar and starts on the same column; the number takes
	// what is left.
	constexpr float VALUE_RESERVE = 68.0f;

	constexpr float CONTROL_WIDTH = PAGE_WIDTH - LABEL_WIDTH - ROW_GAP - VALUE_RESERVE;
	constexpr float CONTROL_HEIGHT = 36.0f;

	constexpr float SLIDER_HEIGHT = 20.0f;
	constexpr float TOGGLE_SIZE = 24.0f;

	constexpr float NOTE_HEIGHT = 60.0f;


	// --- Footer ---
	constexpr float FOOTER_HEIGHT = 46.0f;
	constexpr float FOOTER_BUTTON_GAP = 12.0f;

	constexpr float SAVE_BUTTON_WIDTH = 170.0f;
	constexpr float SECONDARY_BUTTON_WIDTH = 130.0f;

	/** @brief What the buttons leave of the footer, so their right edge lands on the content card's. */
	constexpr float STATUS_WIDTH =
		SHELL_WIDTH - SAVE_BUTTON_WIDTH - SECONDARY_BUTTON_WIDTH * 2.0f - FOOTER_BUTTON_GAP * 3.0f;

	constexpr float STATUS_HEIGHT = 20.0f;

	constexpr float SHELL_HEIGHT = TITLE_HEIGHT + BODY_HEIGHT + FOOTER_HEIGHT + GRID_GAP * 2.0f;


	// --- Colours ---
	// The scene is grayscale with one accent. Amber, as everywhere else in the app, means "needs your
	// attention": here, unsaved changes.
	const Color STATUS_UNSAVED_COLOR{ 0xe0, 0xa0, 0x30, 255 };
	const Color MUTED_COLOR{ 0x9a, 0x9a, 0xa4, 255 };
	const Color LABEL_COLOR{ 0xe8, 0xe8, 0xec, 255 };
	const Color DESCRIPTION_COLOR{ 0x82, 0x82, 0x8c, 255 };
}


void SettingsScene::Save()
{
	PlayerSettingsIO::Save(settings);
	PlayerSettingsIO::Apply(SceneManager::GetCoreContext(), settings);

	if (statusText)
	{
		statusText->SetText("Settings saved.");
		statusText->SetColor(MUTED_COLOR);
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
		// `display` when created, which beats a stylesheet class regardless of specificity. "flex",
		// not "block", so the page's spacing between its rows still applies once it is shown.
		if (pages[i])
			pages[i]->GetComponent<RectTransform>()->SetStyleProperty(UIStyleProperty::DISPLAY, isSelected ? "flex" : "none");
	}
}

template <typename BuildFn>
ObjectHandle<GameObject> SettingsScene::CreatePage(Tab tab, BuildFn&& build)
{
	auto page = GameObject::Instantiate<GameObject>();
	page->SetParent(contentCard);
	page->AddComponent<RectTransform>()->SetSizeDelta({ PAGE_WIDTH, PAGE_HEIGHT });
	page->AddComponent<VerticalLayoutGroup>()->SetSpacing(PAGE_SPACING);

	build(page);

	pages[static_cast<size_t>(tab)] = page;

	return page;
}

void SettingsScene::CreatePageHeading(const ObjectHandle<GameObject>& page, const std::string& heading)
{
	auto headingObject = GameObject::Instantiate<GameObject>();
	headingObject->SetParent(page);
	headingObject->AddComponent<RectTransform>()->SetSizeDelta({ PAGE_WIDTH, HEADING_HEIGHT });
	headingObject->GetComponent<RectTransform>()->AddClass("card-heading");

	auto headingText = headingObject->AddComponent<Text>();
	headingText->SetText(heading);
	headingText->SetFontSize(14.0f);
	headingText->SetColor(MUTED_COLOR);
	headingText->SetAlignment(TextAlignment::LEFT);
	headingText->SetWordWrap(false);
}

void SettingsScene::CreateNote(const ObjectHandle<GameObject>& page, const std::string& message)
{
	auto noteObject = GameObject::Instantiate<GameObject>();
	noteObject->SetParent(page);
	noteObject->AddComponent<RectTransform>()->SetSizeDelta({ PAGE_WIDTH, NOTE_HEIGHT });

	auto noteText = noteObject->AddComponent<Text>();
	noteText->SetText(message);
	noteText->SetFontSize(16.0f);
	noteText->SetColor(MUTED_COLOR);
	noteText->SetAlignment(TextAlignment::LEFT);
}

void SettingsScene::BuildLanguagePage(const ObjectHandle<GameObject>& page)
{
	CreatePageHeading(page, "Interface");

	auto languageRow = CreateRow(page, "Language", "Cosmetic: nothing is translated.");
	auto languageObj = GameObject::Instantiate<GameObject>();
	languageObj->SetParent(languageRow);
	languageObj->AddComponent<RectTransform>()->SetSizeDelta({ CONTROL_WIDTH, CONTROL_HEIGHT });

	auto languageDropdown = languageObj->AddComponent<Dropdown>();
	languageDropdown->SetOptions({ "English", "French", "German" });
	languageDropdown->SetSelectedIndex(0);
}

void SettingsScene::BuildGamePage(const ObjectHandle<GameObject>& page)
{
	CreatePageHeading(page, "Game");

	BuildPlaceholderPage(page, "No game-specific settings in this template: there is no game here, just a showcase.");
}

void SettingsScene::BuildCameraPage(const ObjectHandle<GameObject>& page)
{
	CreatePageHeading(page, "Camera");

	BuildPlaceholderPage(page, "No camera settings in this template: every demo scene uses one fixed camera.");
}

void SettingsScene::BuildScreenPage(const ObjectHandle<GameObject>& page)
{
	CreatePageHeading(page, "Display");

	// Fullscreen: a checkbox carries no caption of its own, so the row's label stands in for it.
	auto fullscreenRow = CreateRow(page, "Fullscreen", "Fill the whole display.");
	auto fullscreenObj = GameObject::Instantiate<GameObject>();
	fullscreenObj->SetParent(fullscreenRow);
	fullscreenObj->AddComponent<RectTransform>()->SetSizeDelta({ TOGGLE_SIZE, TOGGLE_SIZE });
	fullscreenToggle = fullscreenObj->AddComponent<Toggle>();
	fullscreenToggle->SetIsOn(settings.fullscreen);
	fullscreenToggle->OnValueChanged.AddHandle(fullscreenToggle, [this](bool isOn)
	{
		settings.fullscreen = isOn;
		MarkUnsaved();
	});

	// Resolution: dropdown is index-based, but the save file stores actual pixel size -- availableResolutions
	// maps one back to the other.
	auto resolutionRow = CreateRow(page, "Resolution", "Applied when you save.");
	auto resolutionObj = GameObject::Instantiate<GameObject>();
	resolutionObj->SetParent(resolutionRow);
	resolutionObj->AddComponent<RectTransform>()->SetSizeDelta({ CONTROL_WIDTH, CONTROL_HEIGHT });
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
	CreatePageHeading(page, "Volume");

	// Master / Music / SFX volume: three sliders, applied to the AudioManager on Save.
	auto masterRow = CreateRow(page, "Master", "Overall level for everything.");
	masterVolumeSlider = CreateVolumeSlider(masterRow, settings.masterVolume * 100.0f);
	masterVolumeSlider->SetRange(0.0f, 100.0f);
	masterVolumeSlider->SetValue(settings.masterVolume * 100.0f);
	masterVolumeSlider->OnValueChanged.AddHandle(masterVolumeSlider, [this](float value)
	{
		settings.masterVolume = value / 100.0f;
		MarkUnsaved();
	});

	auto musicRow = CreateRow(page, "Music", "Background tracks.");
	musicVolumeSlider = CreateVolumeSlider(musicRow, settings.musicVolume * 100.0f);
	musicVolumeSlider->SetRange(0.0f, 100.0f);
	musicVolumeSlider->SetValue(settings.musicVolume * 100.0f);
	musicVolumeSlider->OnValueChanged.AddHandle(musicVolumeSlider, [this](float value)
	{
		settings.musicVolume = value / 100.0f;
		MarkUnsaved();
	});

	auto sfxRow = CreateRow(page, "Effects", "Short sound effects.");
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
	CreatePageHeading(page, "Profile");

	// Player name: a plain text field, saved and reloaded like every other setting here.
	auto nameRow = CreateRow(page, "Player name", "Up to 20 characters.");
	auto nameObj = GameObject::Instantiate<GameObject>();
	nameObj->SetParent(nameRow);
	nameObj->AddComponent<RectTransform>()->SetSizeDelta({ CONTROL_WIDTH, CONTROL_HEIGHT });
	playerNameField = nameObj->AddComponent<InputField>();
	playerNameField->SetPlaceholder("Player name");
	playerNameField->SetMaxLength(20);
	playerNameField->SetText(settings.playerName);
	playerNameField->OnValueChanged.AddHandle(playerNameField, [this](const std::string& value)
	{
		settings.playerName = value;
		MarkUnsaved();
	});

	CreateNote(page, "Anything that doesn't belong to a specific category lives here.");
}

void SettingsScene::BuildPlaceholderPage(const ObjectHandle<GameObject>& page, const std::string& message)
{
	CreateNote(page, message);
}

ObjectHandle<GameObject> SettingsScene::CreateTabButton(const ObjectHandle<GameObject>& parent, const std::string& text, Tab tab)
{
	auto buttonObject = GameObject::Instantiate<ButtonBlueprint>(text, UIAnchor::CENTER, Vector2F::Zero, Vector2F(TAB_WIDTH, TAB_HEIGHT));
	buttonObject->SetParent(parent);

	auto button = buttonObject->GetButton();
	button->AddClass("tab-button");
	button->OnClick.AddHandle(button, [this, tab]() { SelectTab(tab); });

	tabButtons[static_cast<size_t>(tab)] = button;

	return buttonObject;
}

ComponentHandle<Button> SettingsScene::CreateFooterButton(
	const ObjectHandle<GameObject>& parent,
	const std::string& text,
	float width,
	const std::vector<std::string>& classes)
{
	auto buttonObject = GameObject::Instantiate<ButtonBlueprint>(text, UIAnchor::CENTER, Vector2F::Zero, Vector2F(width, FOOTER_HEIGHT));
	buttonObject->SetParent(parent);

	auto button = buttonObject->GetButton();

	for (const auto& className : classes)
	{
		button->AddClass(className);
	}

	return button;
}

ObjectHandle<GameObject> SettingsScene::CreateRow(
	const ObjectHandle<GameObject>& parent,
	const std::string& label,
	const std::string& description)
{
	auto rowObject = GameObject::Instantiate<GameObject>();
	rowObject->SetParent(parent);
	rowObject->AddComponent<RectTransform>()->SetSizeDelta({ PAGE_WIDTH, ROW_HEIGHT });
	rowObject->AddComponent<HorizontalLayoutGroup>()->SetSpacing(ROW_GAP);
	rowObject->GetComponent<RectTransform>()->AddClass("row");

	// Shorter than the row, so the row's align-items centres it against the control beside it.
	auto labelObject = GameObject::Instantiate<GameObject>();
	labelObject->SetParent(rowObject);
	labelObject->AddComponent<RectTransform>()->SetSizeDelta({ LABEL_WIDTH, LABEL_HEIGHT });
	labelObject->AddComponent<VerticalLayoutGroup>()->SetSpacing(2.0f);

	// The name is what is read; the line under it only says what it does, so it is smaller and dimmer.
	auto nameObject = GameObject::Instantiate<GameObject>();
	nameObject->SetParent(labelObject);
	nameObject->AddComponent<RectTransform>()->SetSizeDelta({ LABEL_WIDTH, LABEL_NAME_HEIGHT });

	auto nameText = nameObject->AddComponent<Text>();
	nameText->SetText(label);
	nameText->SetFontSize(17.0f);
	nameText->SetColor(LABEL_COLOR);
	nameText->SetAlignment(TextAlignment::LEFT);
	// A wrapped label grows the row taller than ROW_HEIGHT, throwing every row after it out of
	// alignment with its control -- one line, however long, keeps every row the same height.
	nameText->SetWordWrap(false);

	auto descriptionObject = GameObject::Instantiate<GameObject>();
	descriptionObject->SetParent(labelObject);
	descriptionObject->AddComponent<RectTransform>()->SetSizeDelta({ LABEL_WIDTH, LABEL_DESCRIPTION_HEIGHT });

	auto descriptionText = descriptionObject->AddComponent<Text>();
	descriptionText->SetText(description);
	descriptionText->SetFontSize(14.0f);
	descriptionText->SetColor(DESCRIPTION_COLOR);
	descriptionText->SetAlignment(TextAlignment::LEFT);
	descriptionText->SetWordWrap(false);

	return rowObject;
}

ComponentHandle<Slider> SettingsScene::CreateVolumeSlider(const ObjectHandle<GameObject>& row, float initialPercent)
{
	// The same flat slider the Physics scene uses, with its number to the right of the bar.
	auto blueprint = GameObject::Instantiate<SliderBlueprint>(
		Vector2F(CONTROL_WIDTH, SLIDER_HEIGHT),
		0.0f, 100.0f,
		initialPercent);
	blueprint->SetParent(row);

	blueprint->SetValueSuffix("%");

	return blueprint->GetSlider();
}


void SettingsScene::Enter()
{
	auto hadSavedFile = PlayerSettingsIO::HasSaveFile();
	settings = PlayerSettingsIO::Load();
	PlayerSettingsIO::Apply(SceneManager::GetCoreContext(), settings);

	// Camera (without one, nothing will render!)
	auto cameraObj = GameObject::Instantiate<GameObject>();
	cameraObj->AddComponent<Camera>();

	// Canvas. The showcase sheet carries the cards, rows, title and buttons the other scenes use; the
	// settings sheet is only what is particular to this one (the category tabs).
	auto canvasObject = GameObject::Instantiate<GameObject>();
	auto canvas = canvasObject->AddComponent<Canvas>();
	canvas->LoadStyleSheet(std::string(Constants::Paths::Files::THEME_STYLESHEET));
	canvas->LoadStyleSheet(std::string(Constants::Paths::Files::EXAMPLE_STYLESHEET));
	canvas->LoadStyleSheet(std::string(Constants::Paths::Files::SETTINGS_STYLESHEET));

	// The shell: title, body and footer stacked, centred as one block.
	auto shellObject = GameObject::Instantiate<GameObject>();
	shellObject->SetParent(canvasObject);

	auto shellRect = shellObject->AddComponent<RectTransform>();
	shellRect->SetAnchorPreset(UIAnchor::CENTER);
	shellRect->SetSizeDelta(Vector2F(SHELL_WIDTH, SHELL_HEIGHT));
	shellRect->AddClass("settings-enter");

	shellObject->AddComponent<VerticalLayoutGroup>()->SetSpacing(GRID_GAP);

	// --- Title ---
	auto titleObject = GameObject::Instantiate<GameObject>();
	titleObject->SetParent(shellObject);
	titleObject->AddComponent<RectTransform>()->SetSizeDelta({ SHELL_WIDTH, TITLE_HEIGHT });
	titleObject->GetComponent<RectTransform>()->AddClass("title");

	auto titleText = titleObject->AddComponent<Text>();
	titleText->SetText("Settings");
	titleText->SetFontSize(TITLE_FONT_SIZE);
	titleText->SetAlignment(TextAlignment::LEFT);
	titleText->SetWordWrap(false);

	// --- Body: categories on the left, the selected one's settings on the right ---
	auto bodyObject = GameObject::Instantiate<GameObject>();
	bodyObject->SetParent(shellObject);
	bodyObject->AddComponent<RectTransform>()->SetSizeDelta({ SHELL_WIDTH, BODY_HEIGHT });
	bodyObject->AddComponent<HorizontalLayoutGroup>()->SetSpacing(GRID_GAP);

	auto sidebarObject = GameObject::Instantiate<GameObject>();
	sidebarObject->SetParent(bodyObject);

	auto sidebarRect = sidebarObject->AddComponent<RectTransform>();
	sidebarRect->SetSizeDelta({ SIDEBAR_WIDTH, BODY_HEIGHT });
	sidebarRect->AddClass("card");
	sidebarRect->AddClass("settings-card");

	sidebarObject->AddComponent<Image>();

	auto sidebarLayout = sidebarObject->AddComponent<VerticalLayoutGroup>();
	sidebarLayout->SetSpacing(TAB_SPACING);
	sidebarLayout->SetPadding(LayoutPadding{ SIDEBAR_PADDING, SIDEBAR_PADDING, SIDEBAR_PADDING, SIDEBAR_PADDING });

	CreateTabButton(sidebarObject, "Language", Tab::LANGUAGE);
	CreateTabButton(sidebarObject, "Game", Tab::GAME);
	CreateTabButton(sidebarObject, "Camera", Tab::CAMERA);
	CreateTabButton(sidebarObject, "Screen", Tab::SCREEN);
	CreateTabButton(sidebarObject, "Sound", Tab::SOUND);
	CreateTabButton(sidebarObject, "Other", Tab::OTHER);

	contentCard = GameObject::Instantiate<GameObject>();
	contentCard->SetParent(bodyObject);

	auto contentRect = contentCard->AddComponent<RectTransform>();
	contentRect->SetSizeDelta({ CONTENT_CARD_WIDTH, BODY_HEIGHT });
	contentRect->AddClass("card");
	contentRect->AddClass("settings-card");

	contentCard->AddComponent<Image>();

	auto contentLayout = contentCard->AddComponent<VerticalLayoutGroup>();
	contentLayout->SetPadding(LayoutPadding{ CONTENT_PADDING, CONTENT_PADDING, CONTENT_PADDING, CONTENT_PADDING });

	// All pages built now, not lazily (see class comment) -- first SelectTab happens later, in Update.
	CreatePage(Tab::LANGUAGE, [this](const ObjectHandle<GameObject>& page) { BuildLanguagePage(page); });
	CreatePage(Tab::GAME, [this](const ObjectHandle<GameObject>& page) { BuildGamePage(page); });
	CreatePage(Tab::CAMERA, [this](const ObjectHandle<GameObject>& page) { BuildCameraPage(page); });
	CreatePage(Tab::SCREEN, [this](const ObjectHandle<GameObject>& page) { BuildScreenPage(page); });
	CreatePage(Tab::SOUND, [this](const ObjectHandle<GameObject>& page) { BuildSoundPage(page); });
	CreatePage(Tab::OTHER, [this](const ObjectHandle<GameObject>& page) { BuildOtherPage(page); });

	// --- Footer: what the page is saying on the left, the actions on the right ---
	// Outside the content card so the status survives tab switches instead of changing with the page.
	auto footerObject = GameObject::Instantiate<GameObject>();
	footerObject->SetParent(shellObject);

	auto footerRect = footerObject->AddComponent<RectTransform>();
	footerRect->SetSizeDelta({ SHELL_WIDTH, FOOTER_HEIGHT });
	footerRect->AddClass("row");

	footerObject->AddComponent<HorizontalLayoutGroup>()->SetSpacing(FOOTER_BUTTON_GAP);

	auto statusObject = GameObject::Instantiate<GameObject>();
	statusObject->SetParent(footerObject);
	statusObject->AddComponent<RectTransform>()->SetSizeDelta({ STATUS_WIDTH, STATUS_HEIGHT });

	statusText = statusObject->AddComponent<Text>();
	statusText->SetText(hadSavedFile ? "Loaded saved settings." : "No saved settings yet, showing defaults.");
	statusText->SetFontSize(15.0f);
	statusText->SetColor(MUTED_COLOR);
	statusText->SetAlignment(TextAlignment::LEFT);
	statusText->SetWordWrap(false);

	// Save is the one action the page is for, so it takes the accent, as Drop does in the Physics scene.
	auto saveButton = CreateFooterButton(footerObject, "Save", SAVE_BUTTON_WIDTH, { "primary", "secondary", "footer-button" });
	saveButton->OnClick.AddHandle(saveButton, [this]() { Save(); });

	auto resetButton = CreateFooterButton(footerObject, "Reset", SECONDARY_BUTTON_WIDTH, { "secondary", "footer-button" });
	resetButton->OnClick.AddHandle(resetButton, [this]() { ResetToDefaults(); });

	auto backButton = CreateFooterButton(footerObject, "Back", SECONDARY_BUTTON_WIDTH, { "secondary", "footer-button" });
	backButton->OnClick.AddHandle(backButton, []() { SceneManager::LoadScene<ExampleScene>(); });

	// A controller needs a navigator to reach the UI at all; the keyboard already gets there on its own.
	canvasObject->AddComponent<PlayerInput>("Player1");

	auto navigator = canvasObject->AddComponent<UINavigator>();
	navigator->SetFirstSelected(tabButtons[static_cast<size_t>(Tab::LANGUAGE)]);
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
