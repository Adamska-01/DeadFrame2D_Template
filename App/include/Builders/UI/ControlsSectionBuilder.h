#pragma once
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <Engine/ECS/Entity/Object/Handle/ObjectHandle.h>


namespace ControlsSectionBuilder
{
	void Build(const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& parent, float sectionWidth);
}