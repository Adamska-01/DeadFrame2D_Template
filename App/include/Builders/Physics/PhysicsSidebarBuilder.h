#pragma once
#include "Components/Physics/BodyDropperComponent.h"
#include "Components/Physics/BoostPadComponent.h"
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <Engine/ECS/Entity/Object/Handle/ObjectHandle.h>


/** @brief The Physics showcase's sidebar: controls, live figures and actions. */
namespace PhysicsSidebarBuilder
{
	void Build(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& canvasObject,
		float height,
		DF2D::Core::PhysicsEngine2D* physicsEngine,
		const DF2D::Engine::ComponentHandle<BodyDropperComponent>& dropper,
		const DF2D::Engine::ComponentHandle<BoostPadComponent>& boostPad);
}