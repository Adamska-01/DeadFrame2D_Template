#pragma once
#include "Components/Particles/ParticleLanesComponent.h"
#include <Core/Math/Vector2.h>
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <Engine/ECS/Entity/Object/Handle/ObjectHandle.h>


/** @brief The wide area where the emitters play, one per preset. */
namespace ParticleStageBuilder
{
	/** @brief Creates the emitters and their background, and adds them to `lanes`. */
	void Build(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& canvasObject,
		const DF2D::Core::Vector2F& canvasSize,
		float uiScale,
		const DF2D::Engine::ComponentHandle<ParticleLanesComponent>& lanes);
}