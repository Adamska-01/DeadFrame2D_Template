#include "Gameplay/Playground/PlaygroundVisuals.h"
#include "Gameplay/Playground/TargetField.h"
#include <Core/Math/Color.h>


using namespace DF2D::Core;


namespace
{
	constexpr int SIZE = 34;

	constexpr float RESPAWN_SECONDS = 1.5f;

	/** @brief Margin from the edges for new targets. */
	constexpr float MARGIN = 60.0f;

	/** @brief Targets appear at least this far from the orb, or they would pop at once. */
	constexpr float CLEARANCE = 154.0f;

	const Color CORAL{ 0xf0, 0x6a, 0x6a, 255 };
}


TargetField::TargetField(const PlaygroundBounds& bounds)
	: bounds(bounds)
{
}

Vector2F TargetField::RandomPoint(const Vector2F& keepClearOf)
{
	std::uniform_real_distribution<float> x(bounds.min.x + MARGIN, bounds.max.x - MARGIN);
	std::uniform_real_distribution<float> y(bounds.min.y + MARGIN, bounds.max.y - MARGIN);

	auto point = Vector2F(x(random), y(random));

	for (auto attempt = 0; attempt < 8 && (point - keepClearOf).Magnitude() < CLEARANCE; ++attempt)
	{
		point = Vector2F(x(random), y(random));
	}

	return point;
}

void TargetField::Pop(Target& target)
{
	target.respawnTime = RESPAWN_SECONDS;

	PlaygroundVisuals::Place(target.object, target.position, 0.0f);
	PlaygroundVisuals::BurstAt(burst, target.position, 40);
}

void TargetField::Build(const Vector2F& keepClearOf)
{
	auto texture = PlaygroundVisuals::CreateDiscTexture(SIZE, CORAL, 7.0f);

	for (auto& target : targets)
	{
		target.object = PlaygroundVisuals::CreateSprite(texture, SIZE, 0);
		target.position = RandomPoint(keepClearOf);

		PlaygroundVisuals::Place(target.object, target.position);
	}

	burst = PlaygroundVisuals::CreateEmitter(CORAL, 0.0f, 260.0f, 18.0f, 0.6f);
}

void TargetField::Update(float deltaTime, const Vector2F& orbPosition)
{
	// Half a target plus half the orb
	constexpr auto RAM_DISTANCE = 40.0f;

	for (auto& target : targets)
	{
		if (target.respawnTime > 0.0f)
		{
			target.respawnTime -= deltaTime;

			if (target.respawnTime <= 0.0f)
			{
				target.position = RandomPoint(orbPosition);

				PlaygroundVisuals::Place(target.object, target.position);
			}
		}
		else if ((target.position - orbPosition).Magnitude() < RAM_DISTANCE)
		{
			Pop(target);
		}
	}
}

bool TargetField::PopAt(const Vector2F& point, float radius)
{
	for (auto& target : targets)
	{
		if (target.respawnTime > 0.0f || (target.position - point).Magnitude() >= SIZE * 0.5f + radius)
			continue;

		Pop(target);

		return true;
	}

	return false;
}

void TargetField::PopAll(const Vector2F& point, float radius)
{
	for (auto& target : targets)
	{
		if (target.respawnTime > 0.0f || (target.position - point).Magnitude() >= radius)
			continue;

		Pop(target);
	}
}