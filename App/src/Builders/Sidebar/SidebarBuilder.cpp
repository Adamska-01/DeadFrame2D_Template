#include "Builders/Sidebar/SidebarBuilder.h"
#include "Constants/UI/Palette.h"
#include "Constants/UI/SidebarLayout.h"
#include "Utilities/UI/UIFactory.h"
#include <Engine/Blueprints/UI/SliderBlueprint.h>
#include <Engine/ECS/Component/UI/Image.h>
#include <Engine/ECS/Component/UI/Layout/ContentSizeFitter.h>
#include <Engine/ECS/Component/UI/Layout/HorizontalLayoutGroup.h>
#include <Engine/ECS/Component/UI/Layout/VerticalLayoutGroup.h>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Data;
using namespace Constants::Palette;
using namespace Constants::SidebarLayout;


namespace
{
	float ControlWidth(float labelWidth)
	{
		return CONTENT_WIDTH - labelWidth - ROW_GAP - SLIDER_VALUE_RESERVE;
	}
}


namespace SidebarBuilder
{
	ObjectHandle<GameObject> CreateSidebar(
		const ObjectHandle<GameObject>& canvasObject,
		float height,
		const LayoutPadding& padding)
	{
		auto sidebar = GameObject::Instantiate<GameObject>();
		sidebar->SetParent(canvasObject);

		// Without border-box, padding would make the card bigger than requested
		auto rect = sidebar->AddComponent<RectTransform>();
		rect->SetAnchorPreset(UIAnchor::TOP_RIGHT);
		rect->SetAnchoredPosition(Vector2F(-SCREEN_MARGIN, SCREEN_MARGIN));
		rect->SetSizeDelta(Vector2F(SIDEBAR_WIDTH, height));
		rect->AddClass("card");
		rect->AddClass("sidebar");

		sidebar->AddComponent<Image>();

		auto layout = sidebar->AddComponent<VerticalLayoutGroup>();
		layout->SetSpacing(ITEM_SPACING);
		layout->SetPadding(padding);

		return sidebar;
	}

	void CreateHeader(
		const ObjectHandle<GameObject>& sidebar,
		const std::string& title,
		const std::string& description)
	{
		auto titleText = UIFactory::CreateText(sidebar, { CONTENT_WIDTH, TITLE_HEIGHT }, title, 40.0f);
		titleText->GetGameObject()->GetComponent<RectTransform>()->AddClass("title");

		// Height follows the text, so the next item starts right after it
		auto descriptionObject = UIFactory::CreateElement(sidebar, { CONTENT_WIDTH, 100.0f });
		descriptionObject->AddComponent<ContentSizeFitter>()->SetVerticalFit(SizeFitMode::FIT_CONTENT);

		auto descriptionText = descriptionObject->AddComponent<Text>();
		descriptionText->SetText(description);
		descriptionText->SetFontSize(16.0f);
		descriptionText->SetColor(MUTED_COLOR);
		descriptionText->SetAlignment(TextAlignment::LEFT);
	}

	void CreateSection(const ObjectHandle<GameObject>& parent, const std::string& heading)
	{
		// An empty item doubles the gap, which separates the sections
		UIFactory::CreateElement(parent, { CONTENT_WIDTH, SECTION_SPACER });

		auto text = UIFactory::CreateText(parent, { CONTENT_WIDTH, HEADING_HEIGHT }, heading, 14.0f, MUTED_COLOR);
		text->GetGameObject()->GetComponent<RectTransform>()->AddClass("card-heading");
	}

	ObjectHandle<GameObject> CreateRow(
		const ObjectHandle<GameObject>& parent,
		const std::string& label,
		float labelWidth)
	{
		auto row = UIFactory::CreateElement(parent, { CONTENT_WIDTH, ROW_HEIGHT });
		row->AddComponent<HorizontalLayoutGroup>()->SetSpacing(ROW_GAP);
		row->GetComponent<RectTransform>()->AddClass("row");

		// Shorter than the row, so it centres against the control
		auto text = UIFactory::CreateText(row, { labelWidth, ROW_HEIGHT * 0.6f }, label, 16.0f, LABEL_COLOR);
		text->GetGameObject()->GetComponent<RectTransform>()->AddClass("row-label");

		return row;
	}

	void CreateSliderRow(
		const ObjectHandle<GameObject>& parent,
		const std::string& label,
		float labelWidth,
		float minValue,
		float maxValue,
		float initialValue,
		const std::string& suffix,
		const std::function<void(float)>& apply)
	{
		auto row = CreateRow(parent, label, labelWidth);

		auto blueprint = GameObject::Instantiate<SliderBlueprint>(
			Vector2F(ControlWidth(labelWidth), SLIDER_HEIGHT),
			minValue,
			maxValue,
			initialValue);
		blueprint->SetParent(row);
		blueprint->SetValueSuffix(suffix);

		auto slider = blueprint->GetSlider();
		slider->OnValueChanged.AddHandle(slider, apply);

		apply(initialValue);
	}

	void CreateToggleRow(
		const ObjectHandle<GameObject>& parent,
		const std::string& label,
		float labelWidth,
		bool initialValue,
		const std::function<void(bool)>& apply)
	{
		auto row = CreateRow(parent, label, labelWidth);

		auto toggle = UIFactory::CreateElement(row, { TOGGLE_SIZE, TOGGLE_SIZE })->AddComponent<Toggle>();
		toggle->SetIsOn(initialValue);
		toggle->OnValueChanged.AddHandle(toggle, apply);

		apply(initialValue);
	}

	ComponentHandle<Dropdown> CreateDropdownRow(
		const ObjectHandle<GameObject>& parent,
		const std::string& label,
		float labelWidth,
		const std::vector<std::string>& options,
		int selectedIndex,
		const std::function<void(int)>& apply)
	{
		auto row = CreateRow(parent, label, labelWidth);

		auto dropdown = UIFactory::CreateElement(row, { ControlWidth(labelWidth), ROW_HEIGHT })->AddComponent<Dropdown>();
		dropdown->SetOptions(options);
		dropdown->SetSelectedIndex(selectedIndex);
		dropdown->OnValueChanged.AddHandle(dropdown, apply);

		return dropdown;
	}
}