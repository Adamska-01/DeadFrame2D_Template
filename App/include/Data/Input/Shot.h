#pragma once
#include <Core/Math/Vector2.h>
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <Engine/ECS/Entity/Object/Handle/ObjectHandle.h>


struct Shot
{
	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> object;

	DF2D::Core::Vector2F position;

	DF2D::Core::Vector2F velocity;

	bool isFlying = false;
};