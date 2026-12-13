#include "Components/Physics/BoostPadComponent.h"
#include <Data/Components/Collision/CollisionInfo.h>
#include <Engine/ECS/Entity/Object/Core/GameObject.h>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Data;


namespace
{
	/** @brief Random sideways push, or a centred ball would bounce in place for ever. */
	constexpr float DRIFT = 2.5f;
}


BoostPadComponent::BoostPadComponent(float launchVelocityY)
	: launchVelocityY(launchVelocityY)
{
}

void BoostPadComponent::Update(float deltaTime)
{
	// Set, not added: a falling body's speed would cancel out an impulse
	for (const auto& body : pendingBodies)
	{
		if (body == nullptr)
			continue;

		body->SetVelocity(Vector2F(random.Range(-DRIFT, DRIFT), launchVelocityY));
	}

	pendingBodies.clear();
}

void BoostPadComponent::Watch(const ComponentHandle<BoxCollider2D>& sensor)
{
	sensor->RegisterContactEnterHandler(sensor, [this](const CollisionInfo& info)
	{
		auto other = info.otherGameObject;

		if (other == nullptr)
			return;

		auto body = other->GetComponent<RigidBody2D>();

		if (body == nullptr)
			return;

		pendingBodies.push_back(body);
	});
}

void BoostPadComponent::Clear()
{
	pendingBodies.clear();
}