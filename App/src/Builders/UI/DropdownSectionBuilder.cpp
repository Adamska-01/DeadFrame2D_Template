#include "Builders/Sidebar/SidebarBuilder.h"
#include "Builders/UI/DropdownSectionBuilder.h"
#include "Builders/UI/UISectionBuilder.h"
#include "Components/UI/DropdownDemoComponent.h"
#include "Constants/UI/SidebarLayout.h"
#include "Constants/UI/UIShowcaseLayout.h"
#include "Utilities/UI/UIFactory.h"
#include <Engine/ECS/Component/UI/Layout/HorizontalLayoutGroup.h>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace Constants::SidebarLayout;
using namespace Constants::UIShowcaseLayout;


namespace
{
	constexpr float READOUT_HEIGHT = 24.0f;

	constexpr float BUTTON_HEIGHT = 48.0f;

	constexpr float BUTTON_SPACING = 12.0f;

	constexpr int BUTTON_COUNT = 3;

	constexpr float BUTTON_WIDTH = (CONTENT_WIDTH - BUTTON_SPACING * (BUTTON_COUNT - 1)) / BUTTON_COUNT;

	constexpr float PICKER_ROW_HEIGHT = CAPTION_HEIGHT + ROW_HEIGHT + READOUT_HEIGHT * 2.0f + SECTION_ITEM_SPACING * 3.0f;

	constexpr float OPTIONS_ROW_HEIGHT = CAPTION_HEIGHT + BUTTON_HEIGHT + SECTION_ITEM_SPACING;


	void CreateOptionButtons(const ObjectHandle<GameObject>& cell, const ComponentHandle<DropdownDemoComponent>& demo)
	{
		auto buttons = UIFactory::CreateElement(cell, { CONTENT_WIDTH, BUTTON_HEIGHT });
		buttons->AddComponent<HorizontalLayoutGroup>()->SetSpacing(BUTTON_SPACING);

		auto addButton = UIFactory::CreateButton(buttons, "Add", Vector2F::Zero, { BUTTON_WIDTH, BUTTON_HEIGHT })
			->GetButton();
		addButton->OnClick.AddHandle(addButton, [demo]() { demo->AddOption(); });

		auto resetButton = UIFactory::CreateButton(buttons, "Reset", Vector2F::Zero, { BUTTON_WIDTH, BUTTON_HEIGHT })
			->GetButton();
		resetButton->OnClick.AddHandle(resetButton, [demo]() { demo->ResetOptions(); });

		auto clearButton = UIFactory::CreateButton(buttons, "Clear", Vector2F::Zero, { BUTTON_WIDTH, BUTTON_HEIGHT })
			->GetButton();
		clearButton->OnClick.AddHandle(clearButton, [demo]() { demo->ClearOptions(); });
	}
}


namespace DropdownSectionBuilder
{
	void Build(const ObjectHandle<GameObject>& parent, float sectionWidth)
	{
		auto inner = UISectionBuilder::InnerWidth(sectionWidth);

		auto section = UISectionBuilder::CreateSection(
			parent,
			sectionWidth,
			UISectionBuilder::SectionHeight({ PICKER_ROW_HEIGHT }),
			"Dropdown",
			"Open the list and pick an option. OnValueChanged carries the new index. The options can be "
			"replaced while it runs, so a list can follow whatever else is on screen.");

		auto row = UISectionBuilder::CreateRow(section, inner, PICKER_ROW_HEIGHT);

		auto pickerCell = UISectionBuilder::CreateControlCell(row, { CONTENT_WIDTH, PICKER_ROW_HEIGHT }, "Dropdown");

		auto dropdown = SidebarBuilder::CreateDropdownRow(pickerCell, "Fruit", LABEL_WIDTH, {}, -1, [](int) {});
		auto selectedText = UISectionBuilder::CreateReadout(pickerCell, CONTENT_WIDTH, "");
		auto countText = UISectionBuilder::CreateReadout(pickerCell, CONTENT_WIDTH, "");

		auto demo = section->AddComponent<DropdownDemoComponent>(dropdown, selectedText, countText);

		dropdown->OnValueChanged.AddHandle(dropdown, [demo](int) { demo->Refresh(); });
		demo->ResetOptions();

		auto optionsCell = UISectionBuilder::CreateControlCell(row, { CONTENT_WIDTH, OPTIONS_ROW_HEIGHT }, "Change the options");

		CreateOptionButtons(optionsCell, demo);
	}
}