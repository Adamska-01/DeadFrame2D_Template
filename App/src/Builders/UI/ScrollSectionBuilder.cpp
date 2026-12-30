#include "Builders/UI/ScrollSectionBuilder.h"
#include "Builders/UI/UISectionBuilder.h"
#include "Components/UI/ScrollDemoComponent.h"
#include "Constants/UI/SidebarLayout.h"
#include "Constants/UI/UIShowcaseLayout.h"
#include "Utilities/Text/TextFormat.h"
#include "Utilities/UI/UIFactory.h"
#include <Engine/ECS/Component/UI/Layout/HorizontalLayoutGroup.h>
#include <Engine/ECS/Component/UI/Layout/VerticalLayoutGroup.h>
#include <Engine/ECS/Component/UI/ScrollView.h>
#include <string>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace Constants::SidebarLayout;
using namespace Constants::UIShowcaseLayout;


namespace
{
	constexpr float AREA_HEIGHT = 220.0f;

	constexpr float ROW_HEIGHT_TOTAL = CAPTION_HEIGHT + CAPTION_GAP + AREA_HEIGHT;

	constexpr float LIST_WIDTH = 400.0f;

	constexpr float LIST_SPACING = 8.0f;

	// Narrower than the list, so items clear the scrollbar
	constexpr float LIST_ITEM_WIDTH = LIST_WIDTH - SCROLLBAR_GUTTER - 8.0f;

	constexpr int INITIAL_ITEMS = 10;

	constexpr int STRIP_TILE_COUNT = 14;

	constexpr float STRIP_TILE_WIDTH = 140.0f;

	constexpr float STRIP_TILE_HEIGHT = 140.0f;

	constexpr float STRIP_SPACING = 12.0f;

	constexpr float BUTTON_HEIGHT = 48.0f;

	constexpr float BUTTON_SPACING = 12.0f;

	constexpr int BUTTON_COUNT = 3;

	constexpr float BUTTON_WIDTH = (CONTENT_WIDTH - BUTTON_SPACING * (BUTTON_COUNT - 1)) / BUTTON_COUNT;


	/** @brief Returns the area that holds the items. */
	ObjectHandle<GameObject> CreateList(const ObjectHandle<GameObject>& row, ComponentHandle<ScrollView>& view)
	{
		auto area = UISectionBuilder::CreateDemoArea(row, { LIST_WIDTH, AREA_HEIGHT }, "ScrollView, vertical");

		view = area->AddComponent<ScrollView>();
		area->AddComponent<VerticalLayoutGroup>()->SetSpacing(LIST_SPACING);

		return area;
	}

	void CreateStrip(const ObjectHandle<GameObject>& row, float width)
	{
		auto area = UISectionBuilder::CreateDemoArea(row, { width, AREA_HEIGHT }, "ScrollView, horizontal");

		auto view = area->AddComponent<ScrollView>();
		view->SetVertical(false);
		view->SetHorizontal(true);

		area->AddComponent<HorizontalLayoutGroup>()->SetSpacing(STRIP_SPACING);

		const char* classes[] = { "tile-a", "tile-b", "tile-c", "tile-d" };

		for (auto i = 0; i < STRIP_TILE_COUNT; ++i)
		{
			UISectionBuilder::CreateTile(area, { STRIP_TILE_WIDTH, STRIP_TILE_HEIGHT }, "Card " + std::to_string(i + 1),
				classes[i % 4]);
		}
	}

	void CreateButtonRow(
		const ObjectHandle<GameObject>& cell,
		const ComponentHandle<ScrollDemoComponent>& demo)
	{
		auto buttons = UIFactory::CreateElement(cell, { CONTENT_WIDTH, BUTTON_HEIGHT });
		buttons->AddComponent<HorizontalLayoutGroup>()->SetSpacing(BUTTON_SPACING);

		auto addButton = UIFactory::CreateButton(buttons, "Add item", Vector2F::Zero, { BUTTON_WIDTH, BUTTON_HEIGHT })
			->GetButton();
		addButton->OnClick.AddHandle(addButton, [demo]() { demo->AddItem(); });

		auto clearButton = UIFactory::CreateButton(buttons, "Clear", Vector2F::Zero, { BUTTON_WIDTH, BUTTON_HEIGHT })
			->GetButton();
		clearButton->OnClick.AddHandle(clearButton, [demo]() { demo->Clear(); });

		auto topButton = UIFactory::CreateButton(buttons, "To top", Vector2F::Zero, { BUTTON_WIDTH, BUTTON_HEIGHT })
			->GetButton();
		topButton->OnClick.AddHandle(topButton, [demo]() { demo->ScrollToTop(); });
	}

	void CreateControls(
		const ObjectHandle<GameObject>& row,
		const ObjectHandle<GameObject>& list,
		const ComponentHandle<ScrollView>& view)
	{
		auto cell = UISectionBuilder::CreateControlCell(row, { CONTENT_WIDTH, ROW_HEIGHT_TOTAL }, "Live controls");

		auto countText = UISectionBuilder::CreateReadout(cell, CONTENT_WIDTH, "");
		auto offsetText = UISectionBuilder::CreateReadout(cell, CONTENT_WIDTH, "Offset: 0, 0");

		view->OnScroll.AddHandle(view, [offsetText](Vector2F offset)
		{
			offsetText->SetText("Offset: " + TextFormat::Decimal(offset.x, 0) + ", " + TextFormat::Decimal(offset.y, 0));
		});

		auto demo = cell->AddComponent<ScrollDemoComponent>(list, view, countText, LIST_ITEM_WIDTH);

		CreateButtonRow(cell, demo);

		for (auto i = 0; i < INITIAL_ITEMS; ++i)
		{
			demo->AddItem();
		}
	}
}


namespace ScrollSectionBuilder
{
	void Build(const ObjectHandle<GameObject>& parent, float sectionWidth)
	{
		auto inner = UISectionBuilder::InnerWidth(sectionWidth);
		auto stripWidth = inner - LIST_WIDTH - CONTENT_WIDTH - CELL_GAP * 2.0f;

		auto section = UISectionBuilder::CreateSection(
			parent,
			sectionWidth,
			UISectionBuilder::SectionHeight({ ROW_HEIGHT_TOTAL }),
			"Scroll views",
			"A scroll view clips whatever is under it and scrolls when the content is larger. Use the wheel, "
			"drag the bar, or add items until the list overflows.");

		auto row = UISectionBuilder::CreateRow(section, inner, ROW_HEIGHT_TOTAL);

		ComponentHandle<ScrollView> view;
		auto list = CreateList(row, view);

		CreateStrip(row, stripWidth);
		CreateControls(row, list, view);
	}
}