#include "Builders/Blueprints/BlueprintSheetBuilder.h"
#include "Constants/UI/BlueprintLayout.h"
#include "Constants/UI/Palette.h"
#include "Constants/UI/SidebarLayout.h"
#include "Utilities/Rendering/PixelImage.h"
#include "Utilities/Scene/SceneSetup.h"
#include "Utilities/UI/UIFactory.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <string>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Data;
using namespace Constants::BlueprintLayout;
using namespace Constants::Palette;
using namespace Constants::SidebarLayout;


namespace
{
	constexpr float CAPTION_INSET = 28.0f;

	/** @brief Grid spacing, and how many cells there are between heavy lines. */
	constexpr int GRID_CELL = 32;

	constexpr int GRID_MAJOR_EVERY = 5;

	constexpr int BRACKET_LENGTH = 36;

	constexpr int BRACKET_THICKNESS = 3;

	constexpr float MAX_INSTANCE_SPACING = 220.0f;

	/** @brief Number of gaps to split a narrow sheet into. */
	constexpr float SHEET_SPACINGS = 5.6f;

	/** @brief Keeps neighbouring instances out of step. */
	constexpr float PHASE_STEP = 0.8f;

	const Color SHEET_COLOR{ 0x0e, 0x0f, 0x13, 255 };

	const Color GRID_COLOR{ 0x16, 0x18, 0x1e, 255 };

	const Color GRID_MAJOR_COLOR{ 0x20, 0x23, 0x2c, 255 };

	const Color AXIS_COLOR{ 0x3c, 0x40, 0x4c, 255 };


	/** @brief Grid, dashed centre line, border and corner brackets. */
	Color SheetPixel(int x, int y, const Vector2I& size)
	{
		auto edgeX = std::min(x, size.x - 1 - x);
		auto edgeY = std::min(y, size.y - 1 - y);

		if ((edgeX < BRACKET_LENGTH && edgeY < BRACKET_THICKNESS) || (edgeY < BRACKET_LENGTH && edgeX < BRACKET_THICKNESS))
			return ACCENT_COLOR;

		if (edgeX == 0 || edgeY == 0)
			return EDGE_COLOR;

		auto fromX = std::abs(x - size.x / 2);
		auto fromY = std::abs(y - size.y / 2);

		if (y == size.y / 2 && fromX % 12 < 6)
			return AXIS_COLOR;

		constexpr auto MAJOR_PITCH = GRID_CELL * GRID_MAJOR_EVERY;

		if (fromX % MAJOR_PITCH == 0 || fromY % MAJOR_PITCH == 0)
			return GRID_MAJOR_COLOR;

		if (fromX % GRID_CELL == 0 || fromY % GRID_CELL == 0)
			return GRID_COLOR;

		return SHEET_COLOR;
	}
}


namespace BlueprintSheetBuilder
{
	SheetLayout LayOut(const ComponentHandle<Canvas>& canvas)
	{
		auto target = SceneSetup::GetTargetSize();

		SheetLayout sheet;
		sheet.uiScale = SceneSetup::GetCanvasScale(canvas);

		// Whole, even pixel sizes keep the lines sharp
		sheet.topLeft = Vector2F(std::round(SCREEN_MARGIN * sheet.uiScale), std::round(SCREEN_MARGIN * sheet.uiScale));

		auto width = target.x - (SCREEN_MARGIN * 2.0f + SIDEBAR_WIDTH) * sheet.uiScale - sheet.topLeft.x;
		auto height = target.y - SCREEN_MARGIN * sheet.uiScale - sheet.topLeft.y;

		sheet.size = Vector2I(
			2 * static_cast<int>(std::round(width * 0.5f)),
			2 * static_cast<int>(std::round(height * 0.5f)));

		// World (0, 0) is the centre of the screen
		sheet.center = Vector2F(
			sheet.topLeft.x + static_cast<float>(sheet.size.x) * 0.5f - target.x * 0.5f,
			sheet.topLeft.y + static_cast<float>(sheet.size.y) * 0.5f - target.y * 0.5f);

		sheet.instanceSpacing = std::min(MAX_INSTANCE_SPACING, static_cast<float>(sheet.size.x) / SHEET_SPACINGS);

		return sheet;
	}

	void CreateSheet(const SheetLayout& sheet)
	{
		PixelImage image(sheet.size);

		for (auto y = 0; y < sheet.size.y; ++y)
		{
			for (auto x = 0; x < sheet.size.x; ++x)
			{
				image.SetPixel(x, y, SheetPixel(x, y, sheet.size));
			}
		}

		SceneSetup::AddSprite(SceneSetup::CreateObject(sheet.center), image.Register(), sheet.size, -10);
	}

	ComponentHandle<Text> CreateCaptions(const ObjectHandle<GameObject>& canvasObject, const SheetLayout& sheet)
	{
		auto left = sheet.topLeft.x / sheet.uiScale + CAPTION_INSET;
		auto top = sheet.topLeft.y / sheet.uiScale + CAPTION_INSET;
		auto width = static_cast<float>(sheet.size.x) / sheet.uiScale - CAPTION_INSET * 2.0f;
		auto bottom = (sheet.topLeft.y + static_cast<float>(sheet.size.y)) / sheet.uiScale - CAPTION_INSET;
		auto right = left + width - 240.0f;

		UIFactory::CreateLabel(canvasObject, "ExampleBlueprint", { left, top }, { 360.0f, 26.0f },
			22.0f, TEXT_COLOR, TextAlignment::LEFT);
		UIFactory::CreateLabel(canvasObject, "One type, instantiated at run time", { left, top + 30.0f }, { 420.0f, 20.0f },
			15.0f, MUTED_COLOR, TextAlignment::LEFT);

		auto countText = UIFactory::CreateLabel(canvasObject, "", { right, top }, { 240.0f, 26.0f },
			22.0f, ACCENT_COLOR, TextAlignment::RIGHT);
		UIFactory::CreateLabel(canvasObject, "instances on the sheet", { right, top + 30.0f }, { 240.0f, 20.0f },
			15.0f, MUTED_COLOR, TextAlignment::RIGHT);

		UIFactory::CreateLabel(canvasObject, "Each rail marks how far its instance swings. Phase keeps them out of step.",
			{ left, bottom - 18.0f }, { width, 18.0f }, 14.0f, DIM_COLOR, TextAlignment::LEFT);

		return countText;
	}

	std::vector<ObjectHandle<SwingStationBlueprint>> CreateStations(
		const ObjectHandle<GameObject>& canvasObject,
		const SheetLayout& sheet)
	{
		std::vector<ObjectHandle<SwingStationBlueprint>> stations;

		for (size_t i = 0; i < MAX_INSTANCES; ++i)
		{
			stations.push_back(GameObject::Instantiate<SwingStationBlueprint>(
				canvasObject,
				"#" + std::to_string(i + 1),
				PHASE_STEP * static_cast<float>(i),
				sheet.uiScale));
		}

		return stations;
	}
}