#include "Builders/Settings/SettingsPagesBuilder.h"
#include "Constants/Paths/AppPaths.h"
#include "Constants/UI/Palette.h"
#include "Constants/UI/SettingsLayout.h"
#include "Scenes/ExampleScene.h"
#include "Scenes/SettingsScene.h"
#include "Utilities/Scene/SceneSetup.h"
#include "Utilities/Settings/PlayerSettingsIO.h"
#include "Utilities/UI/UIFactory.h"
#include <Core/Context/Systems/Rendering/Renderer.h>
#include <Engine/ECS/Component/UI/Image.h>
#include <Engine/ECS/Component/UI/Layout/HorizontalLayoutGroup.h>
#include <Engine/ECS/Component/UI/Layout/VerticalLayoutGroup.h>
#include <Engine/ECS/System/Scene/SceneManager.h>
#include <string>
#include <vector>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Data;
using namespace Constants::Palette;
using namespace Constants::SettingsLayout;


namespace
{
	/** @brief Smaller than the line height, as the text sits high in its line. */
	constexpr float TITLE_HEIGHT = 48.0f;

	constexpr float TITLE_FONT_SIZE = 44.0f;

	constexpr float SIDEBAR_PADDING = 16.0f;

	constexpr float TAB_HEIGHT = 56.0f;

	constexpr float TAB_SPACING = 6.0f;

	constexpr float TAB_WIDTH = SIDEBAR_WIDTH - (SIDEBAR_PADDING + CARD_BORDER) * 2.0f;

	constexpr float FOOTER_HEIGHT = 46.0f;

	constexpr float FOOTER_BUTTON_GAP = 12.0f;

	constexpr float SAVE_BUTTON_WIDTH = 170.0f;

	constexpr float SECONDARY_BUTTON_WIDTH = 130.0f;

	/** @brief Footer space left by the buttons, so they line up with the card. */
	constexpr float STATUS_WIDTH =
		SHELL_WIDTH - SAVE_BUTTON_WIDTH - SECONDARY_BUTTON_WIDTH * 2.0f - FOOTER_BUTTON_GAP * 3.0f;

	constexpr float STATUS_HEIGHT = 20.0f;

	constexpr float SHELL_HEIGHT = TITLE_HEIGHT + BODY_HEIGHT + FOOTER_HEIGHT + GRID_GAP * 2.0f;


	/** @brief Falls back to the current resolution if the OS reports none. */
	std::vector<Vector2I> GetAvailableResolutions()
	{
		auto* renderer = SceneManager::GetCoreContext().renderer;
		std::vector<Vector2I> resolutions = renderer->GetSupportedResolutions();

		if (resolutions.empty())
		{
			resolutions.push_back(renderer->GetResolutionTarget());
		}

		return resolutions;
	}

	ObjectHandle<GameObject> CreateCard(const ObjectHandle<GameObject>& parent, float width)
	{
		auto card = UIFactory::CreateElement(parent, { width, BODY_HEIGHT });

		auto rect = card->GetComponent<RectTransform>();
		rect->AddClass("card");
		rect->AddClass("settings-card");

		card->AddComponent<Image>();

		return card;
	}

	void CreateTabButtons(const ObjectHandle<GameObject>& card, const ComponentHandle<SettingsTabsComponent>& tabs)
	{
		const std::pair<const char*, SettingsTab> entries[] =
		{
			{ "Language", SettingsTab::LANGUAGE },
			{ "Game", SettingsTab::GAME },
			{ "Camera", SettingsTab::CAMERA },
			{ "Screen", SettingsTab::SCREEN },
			{ "Sound", SettingsTab::SOUND },
			{ "Other", SettingsTab::OTHER }
		};

		for (const auto& [text, tab] : entries)
		{
			auto button = UIFactory::CreateButton(card, text, Vector2F::Zero, { TAB_WIDTH, TAB_HEIGHT }, UIAnchor::CENTER)
				->GetButton();
			button->AddClass("tab-button");
			button->OnClick.AddHandle(button, [tabs, tab = tab]() { tabs->Select(tab); });

			tabs->SetButton(tab, button);
		}
	}

	ComponentHandle<Button> CreateFooterButton(
		const ObjectHandle<GameObject>& footer,
		const std::string& text,
		float width,
		const std::vector<std::string>& classes)
	{
		auto button = UIFactory::CreateButton(footer, text, Vector2F::Zero, { width, FOOTER_HEIGHT }, UIAnchor::CENTER)
			->GetButton();

		for (const auto& className : classes)
		{
			button->AddClass(className);
		}

		return button;
	}
}


ObjectHandle<GameObject> SettingsScene::CreateShell(const ObjectHandle<GameObject>& canvasObject)
{
	auto shell = GameObject::Instantiate<GameObject>();
	shell->SetParent(canvasObject);

	auto rect = shell->AddComponent<RectTransform>();
	rect->SetAnchorPreset(UIAnchor::CENTER);
	rect->SetSizeDelta(Vector2F(SHELL_WIDTH, SHELL_HEIGHT));
	rect->AddClass("settings-enter");

	shell->AddComponent<VerticalLayoutGroup>()->SetSpacing(GRID_GAP);

	auto title = UIFactory::CreateText(shell, { SHELL_WIDTH, TITLE_HEIGHT }, "Settings", TITLE_FONT_SIZE);
	title->GetGameObject()->GetComponent<RectTransform>()->AddClass("title");

	return shell;
}

void SettingsScene::CreateBody(
	const ObjectHandle<GameObject>& shell,
	const ComponentHandle<SettingsFormComponent>& form,
	const ComponentHandle<SettingsTabsComponent>& tabs)
{
	auto body = UIFactory::CreateElement(shell, { SHELL_WIDTH, BODY_HEIGHT });
	body->AddComponent<HorizontalLayoutGroup>()->SetSpacing(GRID_GAP);

	auto sidebar = CreateCard(body, SIDEBAR_WIDTH);

	auto sidebarLayout = sidebar->AddComponent<VerticalLayoutGroup>();
	sidebarLayout->SetSpacing(TAB_SPACING);
	sidebarLayout->SetPadding(LayoutPadding{ SIDEBAR_PADDING, SIDEBAR_PADDING, SIDEBAR_PADDING, SIDEBAR_PADDING });

	CreateTabButtons(sidebar, tabs);

	auto contentCard = CreateCard(body, CONTENT_CARD_WIDTH);

	contentCard->AddComponent<VerticalLayoutGroup>()->SetPadding(
		LayoutPadding{ CONTENT_PADDING, CONTENT_PADDING, CONTENT_PADDING, CONTENT_PADDING });

	SettingsPagesBuilder::Build(contentCard, form, tabs);
}

void SettingsScene::CreateFooter(
	const ObjectHandle<GameObject>& shell,
	const ComponentHandle<SettingsFormComponent>& form,
	bool hasSaveFile)
{
	// Outside the card, so it stays when tabs change
	auto footer = UIFactory::CreateElement(shell, { SHELL_WIDTH, FOOTER_HEIGHT });
	footer->GetComponent<RectTransform>()->AddClass("row");
	footer->AddComponent<HorizontalLayoutGroup>()->SetSpacing(FOOTER_BUTTON_GAP);

	form->SetStatusText(UIFactory::CreateText(footer, { STATUS_WIDTH, STATUS_HEIGHT },
		hasSaveFile ? "Loaded saved settings." : "No saved settings yet, showing defaults.",
		15.0f, MUTED_COLOR));

	// Highlight Save, the main action
	auto saveButton = CreateFooterButton(footer, "Save", SAVE_BUTTON_WIDTH, { "primary", "secondary", "footer-button" });
	saveButton->OnClick.AddHandle(saveButton, [form]() { form->Save(); });

	auto resetButton = CreateFooterButton(footer, "Reset", SECONDARY_BUTTON_WIDTH, { "secondary", "footer-button" });
	resetButton->OnClick.AddHandle(resetButton, [form]() { form->ResetToDefaults(); });

	auto backButton = CreateFooterButton(footer, "Back", SECONDARY_BUTTON_WIDTH, { "secondary", "footer-button" });
	backButton->OnClick.AddHandle(backButton, []() { SceneManager::LoadScene<ExampleScene>(); });
}

void SettingsScene::Enter()
{
	auto hasSaveFile = PlayerSettingsIO::HasSaveFile();
	auto settings = PlayerSettingsIO::Load();
	PlayerSettingsIO::Apply(SceneManager::GetCoreContext(), settings);

	SceneSetup::CreateCamera();

	// This sheet only styles the category tabs
	auto canvasObject = SceneSetup::CreateCanvas(Constants::Paths::Files::SETTINGS_STYLESHEET)->GetGameObject();
	auto form = canvasObject->AddComponent<SettingsFormComponent>(settings, GetAvailableResolutions());
	auto tabs = canvasObject->AddComponent<SettingsTabsComponent>();

	auto shell = CreateShell(canvasObject);

	CreateBody(shell, form, tabs);
	CreateFooter(shell, form, hasSaveFile);

	auto firstTab = tabs->GetButton(SettingsTab::LANGUAGE);

	SceneSetup::AddMenuNavigation(canvasObject, firstTab);
}