#include "Builders/Particles/ParticleLaneCardBuilder.h"
#include "Builders/Particles/ParticlePresetCatalog.h"
#include "Builders/Particles/ParticleStageBuilder.h"
#include "Constants/UI/Palette.h"
#include "Utilities/Math/ColorUtils.h"
#include "Utilities/Rendering/PixelImage.h"
#include "Utilities/Scene/SceneSetup.h"
#include "Utilities/UI/UIFactory.h"
#include <algorithm>
#include <cmath>
#include <vector>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Data;
using namespace Constants::Palette;
using namespace Constants::ParticlesLayout;


namespace
{
	constexpr float CAPTION_INSET = 28.0f;

	/** @brief Emitter height on the stage. Most effects rise, some spread all ways. */
	constexpr float EMITTER_HEIGHT_FRACTION = 0.76f;

	constexpr int DOT_SPACING = 32;

	constexpr int BRACKET_LENGTH = 36;

	constexpr int BRACKET_THICKNESS = 3;

	constexpr int PAD_HALF_WIDTH = 42;

	constexpr float GLOW_RADIUS_X = 150.0f;

	constexpr float GLOW_RADIUS_Y = 90.0f;

	constexpr float GLOW_STRENGTH = 0.16f;

	const Color STAGE_COLOR{ 0x0b, 0x0b, 0x0e, 255 };

	const Color DOT_COLOR{ 0x26, 0x26, 0x2e, 255 };

	const Color DIVIDER_COLOR{ 0x1e, 0x1e, 0x25, 255 };

	const Color GROUND_COLOR{ 0x2c, 0x2c, 0x35, 255 };


	/** @brief Dots, lane borders, ground line and a glow under each emitter. */
	Color GroundPixel(int x, int y, int groundY, float laneWidth, const std::vector<Color>& laneColors)
	{
		auto lane = std::min(static_cast<size_t>(static_cast<float>(x) / laneWidth), laneColors.size() - 1);
		auto fromCenter = static_cast<float>(x) - (static_cast<float>(lane) + 0.5f) * laneWidth;
		auto fromGround = static_cast<float>(y - groundY);

		// A glow in the preset's colour
		if (std::fabs(fromCenter) <= PAD_HALF_WIDTH && y >= groundY && y < groundY + 3)
			return laneColors[lane];

		auto isDot = x % DOT_SPACING < 2 && y % DOT_SPACING < 2;
		auto color = isDot ? DOT_COLOR : STAGE_COLOR;
		auto laneLeft = static_cast<int>(std::lround(static_cast<float>(lane) * laneWidth));

		if (lane > 0 && x == laneLeft && y % 10 < 5)
		{
			color = DIVIDER_COLOR;
		}

		if (y == groundY)
		{
			color = GROUND_COLOR;
		}

		auto reach = std::hypot(fromCenter / GLOW_RADIUS_X, fromGround / GLOW_RADIUS_Y);

		if (reach < 1.0f)
		{
			color = ColorUtils::Mix(color, laneColors[lane], (1.0f - reach) * (1.0f - reach) * GLOW_STRENGTH * 2.0f);
		}

		return color;
	}

	/** @brief The ground, with corner brackets. */
	std::string CreateStageTexture(const Vector2I& size, int groundY, const std::vector<Color>& laneColors)
	{
		PixelImage image(size);

		auto laneWidth = static_cast<float>(size.x) / static_cast<float>(laneColors.size());

		for (auto y = 0; y < size.y; ++y)
		{
			for (auto x = 0; x < size.x; ++x)
			{
				auto edgeX = std::min(x, size.x - 1 - x);
				auto edgeY = std::min(y, size.y - 1 - y);
				auto isBracket = (edgeX < BRACKET_LENGTH && edgeY < BRACKET_THICKNESS)
					|| (edgeY < BRACKET_LENGTH && edgeX < BRACKET_THICKNESS);

				if (isBracket)
				{
					image.SetPixel(x, y, ACCENT_COLOR);
				}
				else if (edgeX == 0 || edgeY == 0)
				{
					image.SetPixel(x, y, EDGE_COLOR);
				}
				else
				{
					image.SetPixel(x, y, GroundPixel(x, y, groundY, laneWidth, laneColors));
				}
			}
		}

		return image.Register();
	}

	void CreateHeadings(
		const ObjectHandle<GameObject>& canvasObject,
		const Vector2F& canvasSize,
		const ComponentHandle<ParticleLanesComponent>& lanes)
	{
		auto left = SCREEN_MARGIN + CAPTION_INSET;
		auto top = SCREEN_MARGIN + CAPTION_INSET;
		auto right = canvasSize.x - SCREEN_MARGIN - CAPTION_INSET;

		auto title = UIFactory::CreateLabel(canvasObject, "Particle Emitter Showcase",
			{ left, top }, { 900.0f, 40.0f }, 32.0f, TEXT_COLOR, TextAlignment::LEFT);
		title->GetGameObject()->GetComponent<RectTransform>()->AddClass("title");

		UIFactory::CreateLabel(canvasObject, "Five built-in presets, one ParticleEmitter each",
			{ left, top + 46.0f }, { 600.0f, 20.0f }, 16.0f, MUTED_COLOR, TextAlignment::LEFT);

		lanes->SetTotalText(UIFactory::CreateLabel(canvasObject, "0",
			{ right - 300.0f, top }, { 300.0f, 40.0f }, 32.0f, ACCENT_COLOR, TextAlignment::RIGHT));

		UIFactory::CreateLabel(canvasObject, "particles alive",
			{ right - 300.0f, top + 46.0f }, { 300.0f, 20.0f }, 16.0f, MUTED_COLOR, TextAlignment::RIGHT);
	}
}


namespace ParticleStageBuilder
{
	void Build(
		const ObjectHandle<GameObject>& canvasObject,
		const Vector2F& canvasSize,
		float uiScale,
		const ComponentHandle<ParticleLanesComponent>& lanes)
	{
		auto presets = ParticlePresetCatalog::CreateStagePresets();
		auto target = SceneSetup::GetTargetSize();
		auto targetCenter = target * 0.5f;

		auto stageBottom = canvasSize.y - SCREEN_MARGIN - DOCK_HEIGHT - DOCK_GAP - CARD_HEIGHT - CARD_GAP;

		// Whole pixels keep the lines sharp
		auto left = static_cast<int>(std::round(SCREEN_MARGIN * uiScale));
		auto top = left;

		auto size = Vector2I(
			2 * static_cast<int>(std::round((target.x - left * 2) * 0.5f)),
			2 * static_cast<int>(std::round((stageBottom * uiScale - top) * 0.5f)));

		auto groundY = static_cast<int>(std::round(size.y * EMITTER_HEIGHT_FRACTION));
		auto laneWidth = static_cast<float>(size.x) / static_cast<float>(PRESET_COUNT);

		std::vector<Color> laneColors;

		for (size_t i = 0; i < presets.size(); ++i)
		{
			const auto& properties = presets[i].second;

			// Stage positions are in screen pixels. World (0, 0) is the screen centre.
			auto position = Vector2F(
				left + (static_cast<float>(i) + 0.5f) * laneWidth - targetCenter.x,
				static_cast<float>(top + groundY) - targetCenter.y);

			auto& lane = lanes->GetLane(i);
			lane.base = properties;
			lane.emitter = SceneSetup::CreateObject(position)->AddComponent<ParticleEmitter>(properties);

			// A colour from early in a particle's life looks more typical than the very first
			laneColors.push_back(ColorUtils::Mix(properties.startColor, properties.endColor, 0.35f));
		}

		auto stage = SceneSetup::CreateObject({
			left + size.x * 0.5f - targetCenter.x,
			top + size.y * 0.5f - targetCenter.y });

		// Behind all emitters, including Dust, which sorts low
		SceneSetup::AddSprite(stage, CreateStageTexture(size, groundY, laneColors), size, -10);

		CreateHeadings(canvasObject, canvasSize, lanes);

		for (size_t i = 0; i < presets.size(); ++i)
		{
			ParticleLaneCardBuilder::Build(canvasObject, canvasSize, i, presets[i].first, lanes);
		}
	}
}