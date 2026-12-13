#include "Gameplay/Playground/PlaygroundVisuals.h"
#include "Gameplay/Playground/ShotPool.h"
#include <algorithm>
#include <Core/Math/Color.h>


using namespace DF2D::Core;


namespace
{
	constexpr int SIZE = 12;

	constexpr float SPEED = 950.0f;

	const Color BLUE{ 0x5a, 0xc8, 0xfa, 255 };
}


ShotPool::ShotPool(const PlaygroundBounds& bounds)
	: bounds(bounds)
{
}

void ShotPool::Build(const Vector2F& origin)
{
	auto texture = PlaygroundVisuals::CreateDiscTexture(SIZE, BLUE);

	for (auto& shot : shots)
	{
		shot.object = PlaygroundVisuals::CreateSprite(texture, SIZE, 1);

		PlaygroundVisuals::Place(shot.object, origin, 0.0f);
	}
}

bool ShotPool::Fire(const Vector2F& origin, const Vector2F& direction)
{
	auto shot = std::find_if(shots.begin(), shots.end(), [](const Shot& candidate) { return !candidate.isFlying; });

	if (shot == shots.end())
		return false;

	shot->isFlying = true;
	shot->position = origin;
	shot->velocity = direction * SPEED;

	return true;
}

void ShotPool::Update(float deltaTime, TargetField& targets)
{
	for (auto& shot : shots)
	{
		if (!shot.isFlying)
			continue;

		shot.position += shot.velocity * deltaTime;

		shot.isFlying = shot.position.x > bounds.min.x && shot.position.x < bounds.max.x
			&& shot.position.y > bounds.min.y && shot.position.y < bounds.max.y;

		if (shot.isFlying && targets.PopAt(shot.position, SIZE * 0.5f))
		{
			shot.isFlying = false;
		}

		PlaygroundVisuals::Place(shot.object, shot.position, shot.isFlying ? 1.0f : 0.0f);
	}
}