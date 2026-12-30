#include "Builders/UI/UISectionBuilder.h"
#include "Constants/UI/Palette.h"
#include "Constants/UI/UIShowcaseLayout.h"
#include "Utilities/UI/UIFactory.h"
#include <Engine/ECS/Component/UI/Layout/HorizontalLayoutGroup.h>
#include <Engine/ECS/Component/UI/Layout/VerticalLayoutGroup.h>
#include <Engine/ECS/Component/UI/RectTransform.h>
#include <Engine/ECS/Component/UI/Text.h>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Data;
using namespace Constants::Palette;
using namespace Constants::UIShowcaseLayout;


namespace
{
	constexpr float HEADING_HEIGHT = 22.0f;

	constexpr float READOUT_HEIGHT = 24.0f;

	constexpr float TILE_LABEL_HEIGHT = 20.0f;


	void CreateCaption(const ObjectHandle<GameObject>& cell, float width, const std::string& caption)
	{
		UIFactory::CreateText(cell, { width, CAPTION_HEIGHT }, caption, 14.0f, MUTED_COLOR);
	}

	ObjectHandle<GameObject> CreateCell(const ObjectHandle<GameObject>& row, const Vector2F& size, const std::string& caption)
	{
		auto cell = UIFactory::CreateElement(row, size);
		cell->AddComponent<VerticalLayoutGroup>()->SetSpacing(CAPTION_GAP);

		CreateCaption(cell, size.x, caption);

		return cell;
	}
}


namespace UISectionBuilder
{
	float InnerWidth(float sectionWidth)
	{
		return sectionWidth - SECTION_PADDING * 2.0f;
	}

	float SectionHeight(std::initializer_list<float> rowHeights)
	{
		auto items = 2 + rowHeights.size();
		auto height = SECTION_PADDING * 2.0f + HEADING_HEIGHT + DESCRIPTION_HEIGHT
			+ SECTION_ITEM_SPACING * static_cast<float>(items - 1);

		for (auto rowHeight : rowHeights)
		{
			height += rowHeight;
		}

		return height;
	}

	ObjectHandle<GameObject> CreateSection(
		const ObjectHandle<GameObject>& parent,
		float width,
		float height,
		const std::string& heading,
		const std::string& description)
	{
		auto section = UIFactory::CreateElement(parent, { width, height });

		auto rect = section->GetComponent<RectTransform>();
		rect->AddClass("card");
		rect->AddClass("section");

		auto layout = section->AddComponent<VerticalLayoutGroup>();
		layout->SetSpacing(SECTION_ITEM_SPACING);
		layout->SetPadding(LayoutPadding
		{
			.left = SECTION_PADDING,
			.right = SECTION_PADDING,
			.top = SECTION_PADDING,
			.bottom = SECTION_PADDING
		});

		auto headingText = UIFactory::CreateText(section, { InnerWidth(width), HEADING_HEIGHT }, heading, 14.0f, MUTED_COLOR);
		headingText->GetGameObject()->GetComponent<RectTransform>()->AddClass("card-heading");

		UIFactory::CreateParagraph(section, { InnerWidth(width), DESCRIPTION_HEIGHT }, description, 16.0f, MUTED_COLOR);

		return section;
	}

	ObjectHandle<GameObject> CreateRow(const ObjectHandle<GameObject>& section, float width, float height)
	{
		auto row = UIFactory::CreateElement(section, { width, height });
		row->AddComponent<HorizontalLayoutGroup>()->SetSpacing(CELL_GAP);

		return row;
	}

	ObjectHandle<GameObject> CreateControlCell(
		const ObjectHandle<GameObject>& row,
		const Vector2F& size,
		const std::string& caption)
	{
		auto cell = CreateCell(row, size, caption);
		cell->GetComponent<VerticalLayoutGroup>()->SetSpacing(Constants::UIShowcaseLayout::SECTION_ITEM_SPACING);

		return cell;
	}

	ObjectHandle<GameObject> CreateDemoArea(
		const ObjectHandle<GameObject>& row,
		const Vector2F& size,
		const std::string& caption)
	{
		auto cell = CreateCell(row, { size.x, size.y + CAPTION_HEIGHT + CAPTION_GAP }, caption);

		auto area = UIFactory::CreateElement(cell, size);
		area->GetComponent<RectTransform>()->AddClass("demo-area");

		return area;
	}

	ObjectHandle<GameObject> CreateTile(
		const ObjectHandle<GameObject>& parent,
		const Vector2F& size,
		const std::string& label,
		const std::string& colorClass)
	{
		auto tile = UIFactory::CreateElement(parent, size);
		tile->AddComponent<VerticalLayoutGroup>();

		auto rect = tile->GetComponent<RectTransform>();
		rect->AddClass("demo-tile");
		rect->AddClass(colorClass);

		UIFactory::CreateText(tile, { size.x, TILE_LABEL_HEIGHT }, label, 16.0f, std::nullopt, TextAlignment::CENTER);

		return tile;
	}

	ComponentHandle<Text> CreateReadout(const ObjectHandle<GameObject>& parent, float width, const std::string& value)
	{
		return UIFactory::CreateText(parent, { width, READOUT_HEIGHT }, value, 18.0f, ACCENT_COLOR);
	}
}