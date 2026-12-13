#include "Builders/Blueprints/BlueprintSidebarBuilder.h"
#include "Builders/Sidebar/SidebarBuilder.h"
#include "Constants/UI/BlueprintLayout.h"
#include "Constants/UI/Palette.h"
#include "Constants/UI/SidebarLayout.h"
#include "Scenes/ExampleScene.h"
#include "Utilities/Scene/SceneSetup.h"
#include "Utilities/UI/UIFactory.h"
#include <Engine/ECS/Component/UI/Image.h>
#include <Engine/ECS/Component/UI/Layout/HorizontalLayoutGroup.h>
#include <Engine/ECS/System/Scene/SceneManager.h>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Data;
using namespace Constants::BlueprintLayout;
using namespace Constants::Palette;
using namespace Constants::SidebarLayout;


namespace
{
	constexpr float LABEL_WIDTH = 120.0f;

	constexpr float ENTRY_HEIGHT = 48.0f;

	constexpr float ENTRY_PADDING = 16.0f;

	constexpr float ENTRY_NAME_WIDTH = 180.0f;

	constexpr float ENTRY_TEXT_HEIGHT = 20.0f;

	/** @brief The entry's side edges, which count inside its width. */
	constexpr float ENTRY_BORDERS = 3.0f;

	constexpr float ENTRY_VALUE_WIDTH = CONTENT_WIDTH - ENTRY_BORDERS - ENTRY_PADDING * 2.0f - ENTRY_NAME_WIDTH;

	constexpr float BACK_BUTTON_HEIGHT = 52.0f;

	/** @brief Limits the swing so it stays on the sheet. */
	constexpr float MAX_SWING = 70.0f;


	/** @brief Builds the controls. Returns the one focused first. */
	ComponentHandle<Dropdown> CreateControls(
		const ObjectHandle<GameObject>& sidebar,
		const ComponentHandle<SwingStationsComponent>& stations)
	{
		SidebarBuilder::CreateSection(sidebar, "Live controls");

		auto quantityDropdown = SidebarBuilder::CreateDropdownRow(sidebar, "Quantity", LABEL_WIDTH,
			{ "1", "2", "3", "4", "5" }, INITIAL_COUNT - 1,
			[stations](int index) { stations->SetInstanceCount(index + 1); });

		stations->SetInstanceCount(INITIAL_COUNT);

		SidebarBuilder::CreateSliderRow(sidebar, "Size", LABEL_WIDTH, 40.0f, 200.0f, INITIAL_SIZE_PERCENT, "%",
			[stations](float value) { stations->SetScale(value / 100.0f); });

		// Speed and direction are separate because direction is just one of two
		SidebarBuilder::CreateSliderRow(sidebar, "Spin speed", LABEL_WIDTH, 0.0f, 360.0f, INITIAL_SPIN, "/s",
			[stations](float value) { stations->SetSpinSpeed(value); });

		SidebarBuilder::CreateToggleRow(sidebar, "Reverse spin", LABEL_WIDTH, false,
			[stations](bool isOn) { stations->SetSpinReversed(isOn); });

		SidebarBuilder::CreateSliderRow(sidebar, "Swing", LABEL_WIDTH, 0.0f, MAX_SWING, INITIAL_SWING, "",
			[stations](float value) { stations->SetSwing(value); });

		return quantityDropdown;
	}

	/** @brief One part of the blueprint. Returns the text showing its value. */
	ComponentHandle<Text> CreateComponentEntry(const ObjectHandle<GameObject>& sidebar, const std::string& name, const std::string& value)
	{
		auto entry = UIFactory::CreateElement(sidebar, { CONTENT_WIDTH, ENTRY_HEIGHT });

		auto rect = entry->GetComponent<RectTransform>();
		rect->AddClass("component-entry");
		rect->AddClass("row");

		entry->AddComponent<Image>();
		entry->AddComponent<HorizontalLayoutGroup>()->SetPadding(
			LayoutPadding{ .left = ENTRY_PADDING, .right = ENTRY_PADDING });

		UIFactory::CreateText(entry, { ENTRY_NAME_WIDTH, ENTRY_TEXT_HEIGHT }, name, 16.0f, TEXT_COLOR);

		return UIFactory::CreateText(entry, { ENTRY_VALUE_WIDTH, ENTRY_TEXT_HEIGHT }, value, 14.0f, MUTED_COLOR,
			TextAlignment::RIGHT);
	}

	void CreateBackButton(const ObjectHandle<GameObject>& canvasObject)
	{
		auto backButton = UIFactory::CreateButton(canvasObject, "Back", { -CONTENT_INSET, -CONTENT_INSET },
			{ CONTENT_WIDTH, BACK_BUTTON_HEIGHT }, UIAnchor::BOTTOM_RIGHT)->GetButton();
		backButton->OnClick.AddHandle(backButton, []() { SceneManager::LoadScene<ExampleScene>(); });
	}
}


namespace BlueprintSidebarBuilder
{
	void Build(
		const ObjectHandle<GameObject>& canvasObject,
		float height,
		const ComponentHandle<SwingStationsComponent>& stations,
		const ComponentHandle<Text>& countText)
	{
		auto sidebar = SidebarBuilder::CreateSidebar(canvasObject, height,
			LayoutPadding{ SIDEBAR_PADDING, SIDEBAR_PADDING, SIDEBAR_PADDING, SIDEBAR_PADDING });
		sidebar->GetComponent<RectTransform>()->AddClass("blueprint-sidebar");

		SidebarBuilder::CreateHeader(sidebar, "Blueprints",
			"A blueprint bundles components into a reusable, prefab-like GameObject type. "
			"The controls below are blueprints too, and they drive the ones on stage.");

		auto firstControl = CreateControls(sidebar, stations);

		SidebarBuilder::CreateSection(sidebar, "Composition of one instance");

		auto transformText = CreateComponentEntry(sidebar, "Transform", "");
		CreateComponentEntry(sidebar, "SpriteRenderer", "Window_Icon.png");
		auto motionText = CreateComponentEntry(sidebar, "ExampleComponent", "");

		stations->SetReadouts(countText, transformText, motionText);

		CreateBackButton(canvasObject);

		SceneSetup::AddMenuNavigation(canvasObject, firstControl);
	}
}