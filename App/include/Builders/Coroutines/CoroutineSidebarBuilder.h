#pragma once
#include "Components/Coroutines/CoroutineDemoComponent.h"
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <Engine/ECS/Entity/Object/Handle/ObjectHandle.h>


/**
 * @brief The Coroutines showcase's sidebar: time scale, live figures and actions.
 */
namespace CoroutineSidebarBuilder
{
	void Build(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& canvasObject,
		float height,
		DF2D::Core::CoroutineScheduler* scheduler,
		DF2D::Core::ITimeProvider* frameTimer,
		const DF2D::Engine::ComponentHandle<CoroutineDemoComponent>& demo);
}