#include "Builders/Sidebar/SidebarBuilder.h"
#include "Builders/UI/LayoutSectionBuilder.h"
#include "Builders/UI/UISectionBuilder.h"
#include "Components/UI/LayoutDemoComponent.h"
#include "Constants/UI/SidebarLayout.h"
#include "Constants/UI/UIShowcaseLayout.h"
#include "Utilities/UI/UIFactory.h"
#include <array>
#include <Engine/ECS/Component/UI/Layout/GridLayoutGroup.h>
#include <Engine/ECS/Component/UI/Layout/HorizontalLayoutGroup.h>
#include <Engine/ECS/Component/UI/Layout/LayoutElement.h>
#include <Engine/ECS/Component/UI/Layout/VerticalLayoutGroup.h>
#include <string>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace Constants::SidebarLayout;
using namespace Constants::UIShowcaseLayout;


namespace
{
	constexpr float AREA_HEIGHT = 180.0f;

	constexpr float AREA_ROW_HEIGHT = CAPTION_HEIGHT + CAPTION_GAP + AREA_HEIGHT;

	constexpr float CONTROLS_ROW_HEIGHT = CAPTION_HEIGHT + SECTION_ITEM_SPACING + ROW_HEIGHT * 5.0f + SECTION_ITEM_SPACING * 4.0f;

	constexpr float TILE_SIZE = 56.0f;

	constexpr float WIDE_TILE_WIDTH = 200.0f;

	constexpr float WIDE_TILE_HEIGHT = 40.0f;

	constexpr float COLUMN_WIDTH = 150.0f;

	constexpr float GRID_WIDTH = 280.0f;

	constexpr int GRID_TILE_COUNT = 10;

	constexpr int NESTED_GRID_TILE_COUNT = 6;

	constexpr float NESTED_GRID_TILE_SIZE = 60.0f;

	constexpr float INITIAL_SPACING = 12.0f;

	constexpr float INITIAL_PADDING = 12.0f;

	const std::array<std::string, 4> TILE_CLASSES = { "tile-a", "tile-b", "tile-c", "tile-d" };


	const std::string& TileClass(int index)
	{
		return TILE_CLASSES[static_cast<size_t>(index) % TILE_CLASSES.size()];
	}

	void CreateHorizontalDemo(const ObjectHandle<GameObject>& row, float width, LayoutDemoParts& parts)
	{
		auto area = UISectionBuilder::CreateDemoArea(row, { width, AREA_HEIGHT }, "HorizontalLayoutGroup");
		auto group = area->AddComponent<HorizontalLayoutGroup>();

		for (auto i = 0; i < 4; ++i)
		{
			auto tile = UISectionBuilder::CreateTile(area, { TILE_SIZE, TILE_SIZE }, std::to_string(i + 1), TileClass(i));

			if (i == 2)
			{
				parts.growingTile = tile->AddComponent<LayoutElement>();
				// Without a preferred size it shrinks to fit its content
				parts.growingTile->SetPreferredSize({ TILE_SIZE, TILE_SIZE });
			}
		}

		parts.groups.push_back(group);
		parts.alignedGroups.push_back(group);
	}

	void CreateVerticalDemo(const ObjectHandle<GameObject>& row, float width, LayoutDemoParts& parts)
	{
		auto area = UISectionBuilder::CreateDemoArea(row, { width, AREA_HEIGHT }, "VerticalLayoutGroup");
		auto group = area->AddComponent<VerticalLayoutGroup>();

		for (auto i = 0; i < 3; ++i)
		{
			UISectionBuilder::CreateTile(area, { WIDE_TILE_WIDTH, WIDE_TILE_HEIGHT }, std::to_string(i + 1), TileClass(i));
		}

		parts.groups.push_back(group);
		parts.alignedGroups.push_back(group);
	}

	void CreateGridDemo(const ObjectHandle<GameObject>& row, float width, LayoutDemoParts& parts)
	{
		auto area = UISectionBuilder::CreateDemoArea(row, { width, AREA_HEIGHT }, "GridLayoutGroup");
		auto group = area->AddComponent<GridLayoutGroup>();

		for (auto i = 0; i < GRID_TILE_COUNT; ++i)
		{
			UISectionBuilder::CreateTile(area, { TILE_SIZE, TILE_SIZE }, std::to_string(i + 1), TileClass(i));
		}

		parts.groups.push_back(group);
		parts.grid = group;
	}

	void CreateNestedDemo(const ObjectHandle<GameObject>& row, float width, LayoutDemoParts& parts)
	{
		auto area = UISectionBuilder::CreateDemoArea(row, { width, CONTROLS_ROW_HEIGHT - CAPTION_HEIGHT - CAPTION_GAP }, "Nested groups");
		parts.groups.push_back(area->AddComponent<HorizontalLayoutGroup>());

		auto column = UIFactory::CreateElement(area, { COLUMN_WIDTH, AREA_HEIGHT });
		parts.groups.push_back(column->AddComponent<VerticalLayoutGroup>());

		for (auto i = 0; i < 3; ++i)
		{
			UISectionBuilder::CreateTile(column, { COLUMN_WIDTH, WIDE_TILE_HEIGHT }, std::to_string(i + 1), TileClass(i));
		}

		auto grid = UIFactory::CreateElement(area, { GRID_WIDTH, AREA_HEIGHT });
		parts.groups.push_back(grid->AddComponent<GridLayoutGroup>());

		for (auto i = 0; i < NESTED_GRID_TILE_COUNT; ++i)
		{
			UISectionBuilder::CreateTile(grid, { NESTED_GRID_TILE_SIZE, NESTED_GRID_TILE_SIZE }, std::to_string(i + 1),
				TileClass(i + 1));
		}
	}

	void CreateControls(
		const ObjectHandle<GameObject>& row,
		const ComponentHandle<LayoutDemoComponent>& demo)
	{
		auto cell = UISectionBuilder::CreateControlCell(row, { CONTENT_WIDTH, CONTROLS_ROW_HEIGHT }, "Live controls");

		SidebarBuilder::CreateSliderRow(cell, "Spacing", LABEL_WIDTH, 0.0f, 40.0f, INITIAL_SPACING, "",
			[demo](float value) { demo->SetSpacing(value); });

		SidebarBuilder::CreateSliderRow(cell, "Padding", LABEL_WIDTH, 0.0f, 40.0f, INITIAL_PADDING, "",
			[demo](float value) { demo->SetPadding(value); });

		SidebarBuilder::CreateDropdownRow(cell, "Align", LABEL_WIDTH, { "Start", "Center", "End", "Space between" }, 0,
			[demo](int index) { demo->SetAlignment(index); });

		SidebarBuilder::CreateDropdownRow(cell, "Grid flow", LABEL_WIDTH, { "Rows", "Columns" }, 0,
			[demo](int index) { demo->SetGridFlow(index); });

		SidebarBuilder::CreateToggleRow(cell, "Tile 3 grows", LABEL_WIDTH, false,
			[demo](bool grows) { demo->SetTileGrows(grows); });
	}
}


namespace LayoutSectionBuilder
{
	void Build(const ObjectHandle<GameObject>& parent, float sectionWidth)
	{
		auto inner = UISectionBuilder::InnerWidth(sectionWidth);
		auto cellWidth = (inner - CELL_GAP * 2.0f) / 3.0f;

		auto section = UISectionBuilder::CreateSection(
			parent,
			sectionWidth,
			UISectionBuilder::SectionHeight({ AREA_ROW_HEIGHT, CONTROLS_ROW_HEIGHT }),
			"Layout groups",
			"A layout group places its children, so none of them needs a position. Spacing, padding and "
			"alignment belong to the group, and a LayoutElement lets a child ask for more.");

		LayoutDemoParts parts;

		auto topRow = UISectionBuilder::CreateRow(section, inner, AREA_ROW_HEIGHT);
		CreateHorizontalDemo(topRow, cellWidth, parts);
		CreateVerticalDemo(topRow, cellWidth, parts);
		CreateGridDemo(topRow, cellWidth, parts);

		auto bottomRow = UISectionBuilder::CreateRow(section, inner, CONTROLS_ROW_HEIGHT);
		CreateNestedDemo(bottomRow, cellWidth, parts);

		// The controls call the component when they are created, so it must exist first
		auto demo = section->AddComponent<LayoutDemoComponent>(parts);

		CreateControls(bottomRow, demo);
	}
}