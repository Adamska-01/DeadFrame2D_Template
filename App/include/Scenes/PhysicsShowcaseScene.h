#pragma once
#include "Data/Physics/PlayArea.h"
// Must come before Scene.h, or Scene is left incomplete
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <Engine/ECS/System/Scene/Scene.h>


namespace DF2D::Core
{
	class PhysicsEngine2D;
}


/**
 * @brief Shows the physics: bodies, colliders, contact events and debug draw.
 *
 * Drop bodies into a pen, launch them with the pad and change the rules in the sidebar.
 */
class PhysicsShowcaseScene : public DF2D::Engine::Scene
{
private:
	/** @brief Sizes the pen to the space beside the sidebar. */
	PlayArea LayOutPlayArea(float uiScale) const;

	/** @brief Launch speed (m/s) needed to climb the pen under default gravity. */
	float LaunchVelocityY(const DF2D::Core::PhysicsEngine2D* physicsEngine, const PlayArea& playArea) const;


public:
	PhysicsShowcaseScene() = default;

	virtual ~PhysicsShowcaseScene() override = default;


	virtual void Enter() override;
};