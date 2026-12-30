#include "Builders/UI/InputSectionBuilder.h"
#include "Builders/UI/UISectionBuilder.h"
#include "Constants/UI/Palette.h"
#include "Constants/UI/SidebarLayout.h"
#include "Constants/UI/UIShowcaseLayout.h"
#include "Utilities/UI/UIFactory.h"
#include <algorithm>
#include <cctype>
#include <Engine/ECS/Component/UI/InputField.h>
#include <Engine/ECS/Component/UI/MultilineInputField.h>
#include <string>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace Constants::Palette;
using namespace Constants::SidebarLayout;
using namespace Constants::UIShowcaseLayout;


namespace
{
	constexpr float FIELD_HEIGHT = 36.0f;

	constexpr float READOUT_HEIGHT = 24.0f;

	constexpr float MULTILINE_HEIGHT = 140.0f;

	constexpr int MAX_NAME_LENGTH = 16;

	constexpr float SINGLE_LINE_HEIGHT = CAPTION_HEIGHT + FIELD_HEIGHT + READOUT_HEIGHT * 4.0f + SECTION_ITEM_SPACING * 5.0f;

	constexpr float MULTILINE_ROW_HEIGHT = CAPTION_HEIGHT + MULTILINE_HEIGHT + READOUT_HEIGHT + SECTION_ITEM_SPACING * 2.0f;

	constexpr float ROW_HEIGHT_TOTAL = SINGLE_LINE_HEIGHT;


	bool IsLettersAndDigits(const std::string& value)
	{
		return std::all_of(value.begin(), value.end(),
			[](char character) { return std::isalnum(static_cast<unsigned char>(character)) != 0 || character == ' '; });
	}

	/** @brief The text lines under the field that its events update. */
	struct NameReadouts
	{
		ComponentHandle<Text> greeting;

		ComponentHandle<Text> length;

		ComponentHandle<Text> check;

		ComponentHandle<Text> submitted;
	};

	void ShowName(const NameReadouts& readouts, const std::string& value)
	{
		readouts.greeting->SetText(value.empty() ? "Hello, stranger!" : "Hello, " + value + "!");
		readouts.length->SetText(std::to_string(value.size()) + " / " + std::to_string(MAX_NAME_LENGTH) + " characters");

		if (value.empty())
		{
			readouts.check->SetText("Check: a name is required");
		}
		else if (!IsLettersAndDigits(value))
		{
			readouts.check->SetText("Check: letters and digits only");
		}
		else
		{
			readouts.check->SetText("Check: looks good");
		}
	}

	void CreateSingleLine(const ObjectHandle<GameObject>& row)
	{
		auto cell = UISectionBuilder::CreateControlCell(row, { CONTENT_WIDTH, SINGLE_LINE_HEIGHT }, "InputField");

		auto field = UIFactory::CreateElement(cell, { CONTENT_WIDTH, FIELD_HEIGHT })->AddComponent<InputField>();
		field->SetPlaceholder("Type your name");
		field->SetMaxLength(MAX_NAME_LENGTH);

		NameReadouts readouts
		{
			.greeting = UISectionBuilder::CreateReadout(cell, CONTENT_WIDTH, ""),
			.length = UISectionBuilder::CreateReadout(cell, CONTENT_WIDTH, ""),
			.check = UISectionBuilder::CreateReadout(cell, CONTENT_WIDTH, ""),
			.submitted = UISectionBuilder::CreateReadout(cell, CONTENT_WIDTH, "Press Enter to submit")
		};

		ShowName(readouts, "");

		field->OnValueChanged.AddHandle(field, [readouts](const std::string& value) { ShowName(readouts, value); });
		field->OnSubmit.AddHandle(field, [readouts](const std::string& value)
		{
			readouts.submitted->SetText("Submitted: " + value);
		});
	}

	void CreateMultiline(const ObjectHandle<GameObject>& row)
	{
		auto cell = UISectionBuilder::CreateControlCell(row, { CONTENT_WIDTH, MULTILINE_ROW_HEIGHT }, "MultilineInputField");

		auto field = UIFactory::CreateElement(cell, { CONTENT_WIDTH, MULTILINE_HEIGHT })->AddComponent<MultilineInputField>();
		field->SetPlaceholder("Write a few lines");

		auto countText = UISectionBuilder::CreateReadout(cell, CONTENT_WIDTH, "0 characters, 0 lines");

		field->OnValueChanged.AddHandle(field, [countText](const std::string& value)
		{
			auto lines = value.empty() ? 0 : std::count(value.begin(), value.end(), '\n') + 1;

			countText->SetText(std::to_string(value.size()) + " characters, " + std::to_string(lines) + " lines");
		});
	}

	void CreateNotes(const ObjectHandle<GameObject>& row, float width)
	{
		auto cell = UISectionBuilder::CreateControlCell(row, { width, SINGLE_LINE_HEIGHT }, "What the engine gives you");

		UIFactory::CreateParagraph(cell, { width, 120.0f },
			"OnValueChanged fires on every edit. OnSubmit fires on Enter in a single-line field. "
			"SetMaxLength is the only built-in limit, so anything else, like the letters and digits check "
			"here, is done by reading the text in the handler.",
			15.0f, MUTED_COLOR);
	}
}


namespace InputSectionBuilder
{
	void Build(const ObjectHandle<GameObject>& parent, float sectionWidth)
	{
		auto inner = UISectionBuilder::InnerWidth(sectionWidth);
		auto notesWidth = inner - CONTENT_WIDTH * 2.0f - CELL_GAP * 2.0f;

		auto section = UISectionBuilder::CreateSection(
			parent,
			sectionWidth,
			UISectionBuilder::SectionHeight({ ROW_HEIGHT_TOTAL }),
			"Input fields",
			"Click a field and type. The text below each one is updated from its events, which is how "
			"widgets talk to each other here.");

		auto row = UISectionBuilder::CreateRow(section, inner, ROW_HEIGHT_TOTAL);

		CreateSingleLine(row);
		CreateMultiline(row);
		CreateNotes(row, notesWidth);
	}
}