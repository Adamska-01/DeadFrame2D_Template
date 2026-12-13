#pragma once
#include <Core/Math/Random.h>
#include <Engine/ECS/Component/Collisions/BoxCollider2D.h>
#include <Engine/ECS/Component/Physics/RigidBody2D.h>
#include <Engine/ECS/Entity/Component/Core/GameComponent.h>
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>
#include <vector>


/** @brief Launches anything that touches it. */
class BoostPadComponent : public DF2D::Engine::GameComponent
{
	TYPE_INFO(BoostPadComponent, DF2D::Engine::GameComponent);


private:
	/**
	 * @brief Bodies to launch in the next Update.
	 *
	 * Contacts are reported while the physics world is locked, so the launch has to wait.
	 */
	std::vector<DF2D::Engine::ComponentHandle<DF2D::Engine::RigidBody2D>> pendingBodies;

	DF2D::Core::Random random;

	/** @brief Metres per second. Negative is up. */
	float launchVelocityY;


public:
	explicit BoostPadComponent(float launchVelocityY);


	virtual void Update(float deltaTime) override;


	void Watch(const DF2D::Engine::ComponentHandle<DF2D::Engine::BoxCollider2D>& sensor);

	/** @brief Drops queued launches before their bodies are destroyed. */
	void Clear();
};