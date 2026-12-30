#include "Constants/UI/Palette.h"
#include "Constants/UI/PreviewStyle.h"
#include "Scenes/UIShowcaseScene.h"
#include "Showcases/PreviewSprites.h"
#include "Showcases/UIShowcase.h"
#include "Utilities/Scene/SceneSetup.h"
#include <cmath>
#include <Engine/ECS/Component/Transform.h>
#include <Engine/ECS/System/Scene/SceneManager.h>
#include <vector>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace Constants::PreviewStyle;


namespace
{
	constexpr int TILE_COUNT = 5;

	constexpr float MIN_SPACING = 12.0f;

	constexpr float SPACING_RANGE = 40.0f;

	constexpr float BREATHS_PER_SECOND = 0.3f;

	constexpr float TWO_PI = 6.2831853f;


	/** @brief A row of tiles whose spacing changes over time. */
	Showcase::PreviewUpdate SpawnPreview(
		const ObjectHandle<GameObject>& root,
		const PreviewArea& area,
		const std::string& boxTexture)
	{
		std::vector<ObjectHandle<GameObject>> tiles;

		for (auto i = 0; i < TILE_COUNT; ++i)
		{
			auto tile = SceneSetup::CreateObject({ area.left, area.top + area.height * 0.5f }, root);
			SceneSetup::AddSprite(tile, boxTexture, { BODY_SIZE, BODY_SIZE });

			tiles.push_back(tile);
		}

		return [tiles, area, time = 0.0f](float deltaTime) mutable
		{
			time += deltaTime;

			auto openness = 0.5f + 0.5f * std::sin(time * BREATHS_PER_SECOND * TWO_PI);
			auto spacing = MIN_SPACING + SPACING_RANGE * openness;
			auto step = BODY_SIZE + spacing;
			auto left = area.left + area.width * 0.5f - step * (TILE_COUNT - 1) * 0.5f;

			for (auto i = 0; i < TILE_COUNT; ++i)
			{
				if (tiles[static_cast<size_t>(i)] == nullptr)
					continue;

				tiles[static_cast<size_t>(i)]->GetTransform()->SetWorldPosition(
					{ left + step * static_cast<float>(i), area.top + area.height * 0.5f });
			}
		};
	}

	Color PaintWindow(int x, int y, int, int)
	{
		return x % 36 < 2 && y % 36 < 2 ? Constants::Palette::EDGE_COLOR : WINDOW_COLOR;
	}
}


namespace UIShowcase
{
	Showcase Create()
	{
		auto boxTexture = PreviewSprites::Box();

		return Showcase
		{
			.name = "UI",
			.description = "Layout groups, scroll views, inputs, dropdowns and controls.",
			.open = []() { SceneManager::LoadScene<UIShowcaseScene>(); },
			.preview = [boxTexture](const ObjectHandle<GameObject>& root, const PreviewArea& area)
			{
				return SpawnPreview(root, area, boxTexture);
			},
			.paint = PaintWindow
		};
	}
}
