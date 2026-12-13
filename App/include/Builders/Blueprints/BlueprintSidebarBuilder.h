#pragma once
#include "Components/Blueprints/SwingStationsComponent.h"
#include <Engine/ECS/Component/UI/Text.h>
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <Engine/ECS/Entity/Object/Handle/ObjectHandle.h>


/** @brief The Blueprint showcase's sidebar: live controls and what one instance is made of. */
namespace BlueprintSidebarBuilder
{
	/** @param countText: Text on the sheet showing how many instances there are. */
	void Build(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& canvasObject,
		float height,
		const DF2D::Engine::ComponentHandle<SwingStationsComponent>& stations,
		const DF2D::Engine::ComponentHandle<DF2D::Engine::Text>& countText);
}