#pragma once
#include "Components/Coroutines/CoroutineDemoComponent.h"
#include "Data/Coroutines/CoroutineStage.h"
#include <Core/Math/Vector2.h>
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <Engine/ECS/Entity/Object/Handle/ObjectHandle.h>


/**
 * @brief The Coroutines showcase's stage: one lane for each demonstration.
 */
namespace CoroutineStageBuilder
{
	CoroutineStage CreateStage(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& canvasObject,
		const DF2D::Core::Vector2F& canvasSize);

	void CreateButtons(
		const CoroutineStage& stage,
		const DF2D::Engine::ComponentHandle<CoroutineDemoComponent>& demo);
}