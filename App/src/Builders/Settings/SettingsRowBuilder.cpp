#include "Builders/Settings/SettingsRowBuilder.h"
#include "Constants/UI/Palette.h"
#include "Constants/UI/SettingsLayout.h"
#include "Utilities/UI/UIFactory.h"
#include <Engine/ECS/Component/UI/Layout/HorizontalLayoutGroup.h>
#include <Engine/ECS/Component/UI/Layout/VerticalLayoutGroup.h>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace Constants::Palette;
using namespace Constants::SettingsLayout;


namespace
{
	constexpr float HEADING_HEIGHT = 28.0f;

	constexpr float NOTE_HEIGHT = 60.0f;

	constexpr float ROW_HEIGHT = 80.0f;

	constexpr float ROW_GAP = 32.0f;

	constexpr float LABEL_WIDTH = 380.0f;

	constexpr float LABEL_HEIGHT = 44.0f;

	constexpr float LABEL_NAME_HEIGHT = 22.0f;

	constexpr float LABEL_DESCRIPTION_HEIGHT = 20.0f;

	const Color DESCRIPTION_COLOR{ 0x82, 0x82, 0x8c, 255 };
}


namespace SettingsRowBuilder
{
	void CreateHeading(const ObjectHandle<GameObject>& page, const std::string& heading)
	{
		auto text = UIFactory::CreateText(page, { PAGE_WIDTH, HEADING_HEIGHT }, heading, 14.0f, MUTED_COLOR);
		text->GetGameObject()->GetComponent<RectTransform>()->AddClass("card-heading");
	}

	void CreateNote(const ObjectHandle<GameObject>& page, const std::string& message)
	{
		UIFactory::CreateParagraph(page, { PAGE_WIDTH, NOTE_HEIGHT }, message, 16.0f, MUTED_COLOR);
	}

	ObjectHandle<GameObject> CreateRow(
		const ObjectHandle<GameObject>& page,
		const std::string& label,
		const std::string& description)
	{
		auto row = UIFactory::CreateElement(page, { PAGE_WIDTH, ROW_HEIGHT });
		row->AddComponent<HorizontalLayoutGroup>()->SetSpacing(ROW_GAP);
		row->GetComponent<RectTransform>()->AddClass("row");

		// Shorter than the row, so it centres against the control
		auto labelColumn = UIFactory::CreateElement(row, { LABEL_WIDTH, LABEL_HEIGHT });
		labelColumn->AddComponent<VerticalLayoutGroup>()->SetSpacing(2.0f);

		// No wrapping, or a taller label would misalign the rows below
		UIFactory::CreateText(labelColumn, { LABEL_WIDTH, LABEL_NAME_HEIGHT }, label, 17.0f, TEXT_COLOR);
		UIFactory::CreateText(labelColumn, { LABEL_WIDTH, LABEL_DESCRIPTION_HEIGHT }, description, 14.0f, DESCRIPTION_COLOR);

		return row;
	}
}