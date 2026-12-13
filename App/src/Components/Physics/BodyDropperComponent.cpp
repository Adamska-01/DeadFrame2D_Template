#include "Builders/Physics/PhysicsSprites.h"
#include "Components/Physics/BodyDropperComponent.h"
#include "Constants/Physics/PhysicsShowcaseSizes.h"
#include "Utilities/Scene/SceneSetup.h"
#include <Core/Context/Systems/Physics/PhysicsEngine2D.h>
#include <Data/Components/Physics/BodyDefinition2D.h>
#include <Data/Components/Physics/BodyType2D.h>
#include <Engine/ECS/Component/Collisions/BoxCollider2D.h>
#include <Engine/ECS/Component/Collisions/CircleCollider2D.h>
#include <Engine/ECS/Component/Physics/RigidBody2D.h>
#include <Engine/ECS/Component/Transform.h>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Data;
using namespace Constants::PhysicsShowcaseSizes;


namespace
{
	/** @brief Past this, the oldest body is removed. */
	constexpr size_t MAX_BODIES = 40;

	/** @brief Drop spread, as a fraction of half the pen's width. */
	constexpr float SPAWN_SPREAD_FRACTION = 0.55f;

	constexpr float SPAWN_HEADROOM = 60.0f;

	constexpr float SPAWN_TILT_DEGREES = 30.0f;

	// Names from Core/Resources/Configurations/Physics/CollisionMasks.json
	constexpr std::string_view LEVEL_CATEGORY = "DEFAULT";

	constexpr std::string_view GHOST_CATEGORY = "MASK_5";
}


BodyDropperComponent::BodyDropperComponent(const PlayArea& playArea, PhysicsEngine2D* physicsEngine)
	: playArea(playArea),
	physicsEngine(physicsEngine),
	boxTexture(PhysicsSprites::Box()),
	ballTexture(PhysicsSprites::Ball())
{
}

PhysicsMaterial BodyDropperComponent::BuildBodyMaterial() const
{
	// Use the current settings, so new bodies match those already in the pen
	auto material = PhysicsMaterial();
	material.friction = friction;
	material.restitution = bounciness;
	material.filter = BuildBodyFilter();

	return material;
}

FilterData BodyDropperComponent::BuildBodyFilter() const
{
	auto filter = FilterData();

	if (isGhostLayer && physicsEngine != nullptr)
	{
		// Ghosts still hit the floor and the pad, but not each other
		const auto& masks = physicsEngine->GetCollisionMasks();

		filter.categoryBits = masks.GetMaskFlagByName(std::string(GHOST_CATEGORY));
		filter.maskBits = masks.GetMaskFlagByName(std::string(LEVEL_CATEGORY));
	}

	return filter;
}

template <typename ApplyFn>
void BodyDropperComponent::ForEachBodyCollider(ApplyFn&& apply)
{
	for (const auto& body : bodies)
	{
		if (body == nullptr)
			continue;

		// Only one collider type per body
		if (auto circle = body->GetComponent<CircleCollider2D>())
		{
			apply(*circle);
		}
		else if (auto box = body->GetComponent<BoxCollider2D>())
		{
			apply(*box);
		}
	}
}

void BodyDropperComponent::Drop()
{
	auto isBall = spawnShape == SpawnShape::BALL
		|| (spawnShape == SpawnShape::MIXED && random.Range(0.0f, 1.0f) < 0.5f);

	auto spread = playArea.halfWidth * SPAWN_SPREAD_FRACTION;
	auto position = Vector2F(
		playArea.centerX + random.Range(-spread, spread),
		playArea.topY + SPAWN_HEADROOM);

	auto body = SceneSetup::CreateObject(position);
	body->GetTransform()->SetWorldRotation(random.Range(-SPAWN_TILT_DEGREES, SPAWN_TILT_DEGREES));
	body->AddComponent<RigidBody2D>(BodyDefinition2D{ .position = position, .type = BodyType2D::Dynamic });

	auto material = BuildBodyMaterial();

	if (isBall)
	{
		body->AddComponent<CircleCollider2D>(BALL_RADIUS, Vector2F::Zero, material);
	}
	else
	{
		body->AddComponent<BoxCollider2D>(Vector2F(BOX_SIZE, BOX_SIZE), Vector2F::Zero, 0.0f, material);
	}

	// Match the collider, so debug outlines line up
	auto spriteSize = static_cast<int>(isBall ? BALL_RADIUS * 2.0f : BOX_SIZE);

	SceneSetup::AddSprite(body, isBall ? ballTexture : boxTexture, { spriteSize, spriteSize });

	bodies.push_back(body);

	while (bodies.size() > MAX_BODIES)
	{
		auto oldest = bodies.front();

		bodies.pop_front();

		if (oldest != nullptr)
		{
			oldest->Destroy();
		}
	}
}

void BodyDropperComponent::Clear()
{
	for (const auto& body : bodies)
	{
		if (body != nullptr)
		{
			body->Destroy();
		}
	}

	bodies.clear();
}

void BodyDropperComponent::SetSpawnShape(SpawnShape value)
{
	spawnShape = value;
}

void BodyDropperComponent::SetBounciness(float value)
{
	bounciness = value;

	ForEachBodyCollider([this](Collider2D& collider) { collider.SetRestitution(bounciness); });
}

void BodyDropperComponent::SetFriction(float value)
{
	friction = value;

	ForEachBodyCollider([this](Collider2D& collider) { collider.SetFriction(friction); });
}

void BodyDropperComponent::SetGhostLayer(bool value)
{
	isGhostLayer = value;

	auto filter = BuildBodyFilter();

	ForEachBodyCollider([&filter](Collider2D& collider) { collider.SetFilter(filter); });
}

size_t BodyDropperComponent::GetBodyCount() const
{
	return bodies.size();
}

size_t BodyDropperComponent::GetMaxBodies() const
{
	return MAX_BODIES;
}