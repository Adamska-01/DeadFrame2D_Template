#include "Blueprints/ExampleBlueprint.h"
#include "Constants/UI/PreviewStyle.h"
#include "Scenes/BlueprintShowcaseScene.h"
#include "Showcases/BlueprintsShowcase.h"
#include <Engine/ECS/Component/Rendering/SpriteRenderer.h>
#include <Engine/ECS/System/Scene/SceneManager.h>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace Constants::PreviewStyle;


namespace
{
	constexpr int DRAW_SIZE = 120;

	constexpr Color GRID_COLOR{ 0x1a, 0x1c, 0x23, 255 };


	/** @brief Three copies, moving out of step. */
	Showcase::PreviewUpdate SpawnPreview(const ObjectHandle<GameObject>& root, const PreviewArea& area)
	{
		for (auto i = 0; i < 3; ++i)
		{
			auto blueprint = GameObject::Instantiate<ExampleBlueprint>(
				Vector2F(area.left + area.width * (0.25f + 0.25f * i), area.top + area.height * 0.5f),
				0.9f * i);
			blueprint->SetParent(root);
			blueprint->GetMotion()->SetAmplitude(90.0f);

			if (auto sprite = blueprint->GetComponent<SpriteRenderer>(); sprite != nullptr)
			{
				sprite->SetDrawSize(Vector2I(DRAW_SIZE, DRAW_SIZE));
			}
		}

		return {};
	}

	Color PaintWindow(int x, int y, int width, int height)
	{
		auto isGrid = (x - width / 2) % 32 == 0 || (y - height / 2) % 32 == 0;

		return isGrid ? GRID_COLOR : WINDOW_COLOR;
	}
}


namespace BlueprintsShowcase
{
	Showcase Create()
	{
		return Showcase
		{
			.name = "Blueprints",
			.description = "Reusable GameObject types, built from components and tuned live.",
			.open = []() { SceneManager::LoadScene<BlueprintShowcaseScene>(); },
			.preview = SpawnPreview,
			.paint = PaintWindow
		};
	}
}