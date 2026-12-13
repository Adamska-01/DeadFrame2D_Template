#pragma once
#include "Data/Physics/PlayArea.h"
#include "Data/Physics/SpawnShape.h"
#include <Core/Math/Random.h>
#include <Data/Components/Collision/FilterData.h>
#include <Data/Components/Collision/PhysicsMaterial.h>
#include <deque>
#include <Engine/ECS/Entity/Component/Core/GameComponent.h>
#include <Engine/ECS/Entity/Object/Handle/ObjectHandle.h>
#include <string>


namespace DF2D::Core
{
	class PhysicsEngine2D;
}


/** @brief Drops bodies and applies the sidebar's material settings to them. */
class BodyDropperComponent : public DF2D::Engine::GameComponent
{
	TYPE_INFO(BodyDropperComponent, DF2D::Engine::GameComponent);


private:
	PlayArea playArea;

	DF2D::Core::PhysicsEngine2D* physicsEngine;

	/** @brief Oldest first, so it is the first to be removed. */
	std::deque<DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>> bodies;

	std::string boxTexture;

	std::string ballTexture;

	DF2D::Core::Random random;

	SpawnShape spawnShape = SpawnShape::MIXED;

	float bounciness = 0.2f;

	float friction = 0.3f;

	bool isGhostLayer = false;


	DF2D::Data::PhysicsMaterial BuildBodyMaterial() const;

	/** @brief The normal collision filter, or the ghost one. */
	DF2D::Data::FilterData BuildBodyFilter() const;

	template <typename ApplyFn>
	void ForEachBodyCollider(ApplyFn&& apply);


public:
	BodyDropperComponent(const PlayArea& playArea, DF2D::Core::PhysicsEngine2D* physicsEngine);


	void Drop();

	/** @brief Removes the dropped bodies, not the level. */
	void Clear();

	void SetSpawnShape(SpawnShape value);

	void SetBounciness(float value);

	void SetFriction(float value);

	/** @brief Ghost bodies hit the level but not each other. */
	void SetGhostLayer(bool value);

	size_t GetBodyCount() const;

	size_t GetMaxBodies() const;
};