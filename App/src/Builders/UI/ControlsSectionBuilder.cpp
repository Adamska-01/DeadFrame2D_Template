#include "Builders/Sidebar/SidebarBuilder.h"
#include "Builders/UI/ControlsSectionBuilder.h"
#include "Builders/UI/UISectionBuilder.h"
#include "Constants/UI/SidebarLayout.h"
#include "Constants/UI/UIShowcaseLayout.h"
#include "Showcases/PreviewSprites.h"
#include "Utilities/UI/UIFactory.h"
#include <Engine/ECS/Component/UI/Image.h>
#include <Engine/ECS/Component/UI/Layout/VerticalLayoutGroup.h>
#include <Engine/ECS/Component/UI/RectTransform.h>
#include <string>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace Constants::SidebarLayout;
using namespace Constants::UIShowcaseLayout;


namespace
{
	constexpr float BUTTON_HEIGHT = 48.0f;

	constexpr float READOUT_HEIGHT = 24.0f;

	constexpr float IMAGE_AREA_HEIGHT = 120.0f;

	constexpr float MIN_IMAGE_SIZE = 24.0f;

	constexpr float MAX_IMAGE_SIZE = 112.0f;

	constexpr float INITIAL_IMAGE_SIZE = 64.0f;

	constexpr float ROW_HEIGHT_TOTAL = CAPTION_HEIGHT + ROW_HEIGHT + READOUT_HEIGHT + IMAGE_AREA_HEIGHT
		+ SECTION_ITEM_SPACING * 3.0f;


	void CreateButtonCell(const ObjectHandle<GameObject>& row, float width)
	{
		auto cell = UISectionBuilder::CreateControlCell(row, { width, ROW_HEIGHT_TOTAL }, "Button and text");

		auto button = UIFactory::CreateButton(cell, "Click me", Vector2F::Zero, { CONTENT_WIDTH, BUTTON_HEIGHT })->GetButton();
		auto countText = UISectionBuilder::CreateReadout(cell, CONTENT_WIDTH, "Clicked 0 times");

		button->OnClick.AddHandle(button, [countText, clicks = 0]() mutable
		{
			++clicks;

			countText->SetText("Clicked " + std::to_string(clicks) + (clicks == 1 ? " time" : " times"));
		});
	}

	void CreateToggleCell(const ObjectHandle<GameObject>& row, float width)
	{
		auto cell = UISectionBuilder::CreateControlCell(row, { width, ROW_HEIGHT_TOTAL }, "Toggle, which doubles as a checkbox");

		auto button = UIFactory::CreateButton(cell, "Press me", Vector2F::Zero, { CONTENT_WIDTH, BUTTON_HEIGHT })->GetButton();
		auto stateText = UISectionBuilder::CreateReadout(cell, CONTENT_WIDTH, "");

		// The toggle calls the handler when created, which sets the button and text
		SidebarBuilder::CreateToggleRow(cell, "Enabled", LABEL_WIDTH, true, [button, stateText](bool isOn)
		{
			button->SetInteractable(isOn);

			stateText->SetText(isOn ? "The button listens" : "The button ignores clicks");
		});
	}

	void CreateSliderCell(const ObjectHandle<GameObject>& row, float width)
	{
		auto cell = UISectionBuilder::CreateControlCell(row, { width, ROW_HEIGHT_TOTAL }, "Slider and image");

		auto area = UIFactory::CreateElement(cell, { CONTENT_WIDTH, IMAGE_AREA_HEIGHT });
		area->AddComponent<VerticalLayoutGroup>();
		area->GetComponent<RectTransform>()->AddClass("demo-area");

		auto picture = UIFactory::CreateElement(area, { INITIAL_IMAGE_SIZE, INITIAL_IMAGE_SIZE });
		picture->AddComponent<Image>()->SetSprite(PreviewSprites::Ball());

		auto pictureRect = picture->GetComponent<RectTransform>();

		SidebarBuilder::CreateSliderRow(cell, "Size", LABEL_WIDTH, MIN_IMAGE_SIZE, MAX_IMAGE_SIZE, INITIAL_IMAGE_SIZE, "px",
			[pictureRect](float value) { pictureRect->SetSizeDelta({ value, value }); });
	}
}


namespace ControlsSectionBuilder
{
	void Build(const ObjectHandle<GameObject>& parent, float sectionWidth)
	{
		auto inner = UISectionBuilder::InnerWidth(sectionWidth);
		auto cellWidth = (inner - CELL_GAP * 2.0f) / 3.0f;

		auto section = UISectionBuilder::CreateSection(
			parent,
			sectionWidth,
			UISectionBuilder::SectionHeight({ ROW_HEIGHT_TOTAL }),
			"Buttons, toggles, sliders, text and images",
			"Each control reports through a delegate. Here a click updates a text, a toggle enables another "
			"control, and a slider resizes an image.");

		auto row = UISectionBuilder::CreateRow(section, inner, ROW_HEIGHT_TOTAL);

		CreateButtonCell(row, cellWidth);
		CreateToggleCell(row, cellWidth);
		CreateSliderCell(row, cellWidth);
	}
}