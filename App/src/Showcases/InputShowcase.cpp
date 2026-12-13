#include "Constants/Paths/AppPaths.h"
#include "Constants/UI/Palette.h"
#include "Constants/UI/PreviewStyle.h"
#include "Scenes/InputShowcaseScene.h"
#include "Showcases/InputShowcase.h"
#include "Showcases/PreviewSprites.h"
#include "Utilities/Scene/SceneSetup.h"
#include <cmath>
#include <Data/Components/Particles/ParticlePresets.h>
#include <Engine/ECS/Component/Particles/ParticleEmitter.h>
#include <Engine/ECS/Component/Transform.h>
#include <Engine/ECS/System/Scene/SceneManager.h>
#include <vector>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Data;
using namespace Constants::PreviewStyle;


namespace
{
	/** @brief Time to cross one side of the square. */
	constexpr float SIDE_SECONDS = 0.9f;


	ComponentHandle<SpriteRenderer> CreateSprite(
		const ObjectHandle<GameObject>& root,
		const std::string& texture,
		const Vector2F& position)
	{
		return SceneSetup::AddSprite(SceneSetup::CreateObject(position, root), texture, { BODY_SIZE, BODY_SIZE });
	}

	/** @brief Four keys in keyboard layout, ordered up, right, down, left. */
	std::vector<ComponentHandle<SpriteRenderer>> CreateKeys(
		const ObjectHandle<GameObject>& root,
		const Vector2F& origin,
		const std::string& texture)
	{
		auto step = BODY_SIZE * 1.15f;

		return
		{
			CreateSprite(root, texture, origin + Vector2F(0.0f, -step)),
			CreateSprite(root, texture, origin + Vector2F(step, 0.0f)),
			CreateSprite(root, texture, origin),
			CreateSprite(root, texture, origin + Vector2F(-step, 0.0f))
		};
	}

	ObjectHandle<GameObject> CreateTrail(const ObjectHandle<GameObject>& root, const Vector2F& position)
	{
		auto trail = ParticlePresets::Fire(Constants::Paths::Files::PARTICLE_DOT);
		trail.shapeSize = Vector2F::Zero;
		trail.gravity = Vector2F::Zero;
		trail.startSpeedMin = 0.0f;
		trail.startSpeedMax = 12.0f;
		trail.startSizeMin = 18.0f;
		trail.startSizeMax = 26.0f;
		trail.emissionRate = 60.0f;
		trail.maxParticles = 200;

		return SceneSetup::CreateObject(position, root)->AddComponent<ParticleEmitter>(trail)->GetGameObject();
	}

	/** @brief Orb position after `time` seconds. */
	Vector2F OrbPosition(const Vector2F& center, float reach, float time)
	{
		// Starts bottom left, so it moves up first
		const Vector2F corners[] = { { -1.0f, 1.0f }, { -1.0f, -1.0f }, { 1.0f, -1.0f }, { 1.0f, 1.0f } };

		auto side = static_cast<int>(time / SIDE_SECONDS) % 4;
		auto along = time / SIDE_SECONDS - side;
		along = along * along * (3.0f - 2.0f * along);

		return center + (corners[side] + (corners[(side + 1) % 4] - corners[side]) * along) * reach;
	}

	/** @brief An orb moving in a square as the keys light up. */
	Showcase::PreviewUpdate SpawnPreview(
		const ObjectHandle<GameObject>& root,
		const PreviewArea& area,
		const std::string& keyTexture,
		const std::string& litKeyTexture,
		const std::string& orbTexture)
	{
		auto keys = CreateKeys(root, { area.left + area.width * 0.25f, area.top + area.height * 0.55f }, keyTexture);

		auto center = Vector2F(area.left + area.width * 0.67f, area.top + area.height * 0.5f);
		auto reach = area.height * 0.25f;
		auto orb = CreateSprite(root, orbTexture, center + Vector2F(-reach, reach))->GetGameObject();
		auto trail = CreateTrail(root, center + Vector2F(-reach, reach));

		return [keys, orb, trail, center, reach, keyTexture, litKeyTexture, time = 0.0f, held = -1](float deltaTime) mutable
		{
			time = std::fmod(time + deltaTime, SIDE_SECONDS * 4.0f);

			auto position = OrbPosition(center, reach, time);

			if (orb != nullptr)
			{
				orb->GetTransform()->SetWorldPosition(position);
			}

			if (trail != nullptr)
			{
				trail->GetTransform()->SetWorldPosition(position);
			}

			auto side = static_cast<int>(time / SIDE_SECONDS) % 4;

			if (side == held)
				return;

			held = side;

			for (auto i = 0; i < static_cast<int>(keys.size()); ++i)
			{
				if (keys[i] != nullptr)
				{
					keys[i]->LoadSprite(i == side ? litKeyTexture : keyTexture);
				}
			}
		};
	}

	Color PaintWindow(int x, int y, int, int)
	{
		return x % 36 < 2 && y % 36 < 2 ? Constants::Palette::EDGE_COLOR : WINDOW_COLOR;
	}
}


namespace InputShowcase
{
	Showcase Create()
	{
		auto keyTexture = PreviewSprites::Key(false);
		auto litKeyTexture = PreviewSprites::Key(true);
		auto orbTexture = PreviewSprites::Ball();

		return Showcase
		{
			.name = "Input",
			.description = "Keyboard, mouse and controller in one playground.",
			.open = []() { SceneManager::LoadScene<InputShowcaseScene>(); },
			.preview = [keyTexture, litKeyTexture, orbTexture](const ObjectHandle<GameObject>& root, const PreviewArea& area)
			{
				return SpawnPreview(root, area, keyTexture, litKeyTexture, orbTexture);
			},
			.paint = PaintWindow
		};
	}
}