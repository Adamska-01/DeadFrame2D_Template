#include "Constants/UI/Palette.h"
#include "Constants/UI/PreviewStyle.h"
#include "Scenes/CoroutineShowcaseScene.h"
#include "Showcases/CoroutinesShowcase.h"
#include "Showcases/PreviewSprites.h"
#include "Utilities/Scene/SceneSetup.h"
#include <Core/Context/Systems/Coroutines/CoroutineScheduler.h>
#include <Engine/ECS/Component/Transform.h>
#include <Engine/ECS/System/Scene/SceneManager.h>
#include <Utilities/Helpers/Coroutines/CoroutineHelpers.h>
#include <vector>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Utilities;
using namespace Constants::PreviewStyle;


namespace
{
	constexpr int STOP_COUNT = 4;

	constexpr float HOP_SECONDS = 0.6f;

	/** @brief Draws the ball over the stops. */
	constexpr int BALL_SORT_OFFSET = 1;


	/**
	 * @brief Hops the ball from stop to stop until it is gone.
	 *
	 * The ball is a handle, not a pointer, so the loop can tell when the preview was
	 * destroyed and end by itself. Nothing else cancels it.
	 */
	Task HopBetweenStops(ObjectHandle<GameObject> ball, std::vector<Vector2F> stops)
	{
		for (size_t stop = 0; ball != nullptr; stop = (stop + 1) % stops.size())
		{
			ball->GetTransform()->SetWorldPosition(stops[stop]);

			co_await CoroutineHelpers::WaitSeconds(HOP_SECONDS);
		}
	}

	/** @brief A ball that hops along a row of boxes, one coroutine step at a time. */
	Showcase::PreviewUpdate SpawnPreview(
		const ObjectHandle<GameObject>& root,
		const PreviewArea& area,
		const std::string& ballTexture,
		const std::string& boxTexture)
	{
		std::vector<Vector2F> stops;

		for (auto i = 0; i < STOP_COUNT; ++i)
		{
			auto position = Vector2F(
				area.left + area.width * (0.2f + 0.2f * static_cast<float>(i)),
				area.top + area.height * 0.5f);

			SceneSetup::AddSprite(SceneSetup::CreateObject(position, root), boxTexture, { BODY_SIZE, BODY_SIZE });

			stops.push_back(position);
		}

		auto ball = SceneSetup::CreateObject(stops.front(), root);
		SceneSetup::AddSprite(ball, ballTexture, { BODY_SIZE, BODY_SIZE }, BALL_SORT_OFFSET);

		SceneManager::GetCoreContext().coroutineScheduler->StartCoroutine(HopBetweenStops(ball, stops));

		return {};
	}

	Color PaintWindow(int x, int y, int width, int height)
	{
		auto isDash = y == height / 2 && x % 12 < 6;

		return isDash ? Constants::Palette::EDGE_COLOR : WINDOW_COLOR;
	}
}


namespace CoroutinesShowcase
{
	Showcase Create()
	{
		auto ballTexture = PreviewSprites::Ball();
		auto boxTexture = PreviewSprites::Box();

		return Showcase
		{
			.name = "Coroutines",
			.description = "Functions that wait: delays, per-frame loops, cancelling and hand-offs.",
			.open = []() { SceneManager::LoadScene<CoroutineShowcaseScene>(); },
			.preview = [ballTexture, boxTexture](const ObjectHandle<GameObject>& root, const PreviewArea& area)
			{
				return SpawnPreview(root, area, ballTexture, boxTexture);
			},
			.paint = PaintWindow
		};
	}
}