#pragma once
#include "Components/Particles/ParticleLanesComponent.h"
#include <Core/Math/Vector2.h>
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <Engine/ECS/Entity/Object/Handle/ObjectHandle.h>
#include <string>


/** @brief The card under each emitter, showing its live numbers. */
namespace ParticleLaneCardBuilder
{
	void Build(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& canvasObject,
		const DF2D::Core::Vector2F& canvasSize,
		size_t index,
		const std::string& name,
		const DF2D::Engine::ComponentHandle<ParticleLanesComponent>& lanes);
}