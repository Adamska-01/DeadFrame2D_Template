#pragma once
#include "Components/Physics/BodyDropperComponent.h"
#include <Engine/ECS/Component/UI/Text.h>
#include <Engine/ECS/Entity/Component/Core/GameComponent.h>
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>


/** @brief Updates the live numbers in the sidebar. */
class PhysicsStatsComponent : public DF2D::Engine::GameComponent
{
	TYPE_INFO(PhysicsStatsComponent, DF2D::Engine::GameComponent);


private:
	DF2D::Engine::ComponentHandle<BodyDropperComponent> dropper;

	DF2D::Core::PhysicsEngine2D* physicsEngine;

	DF2D::Engine::ComponentHandle<DF2D::Engine::Text> bodiesText;

	DF2D::Engine::ComponentHandle<DF2D::Engine::Text> gravityText;


public:
	PhysicsStatsComponent(
		const DF2D::Engine::ComponentHandle<BodyDropperComponent>& dropper,
		DF2D::Core::PhysicsEngine2D* physicsEngine,
		const DF2D::Engine::ComponentHandle<DF2D::Engine::Text>& bodiesText,
		const DF2D::Engine::ComponentHandle<DF2D::Engine::Text>& gravityText);


	virtual void Update(float deltaTime) override;
};