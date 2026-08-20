#pragma once
#include <Core/Math/Vector2.h>
#include <Engine/ECS/Entity/Object/Core/GameObject.h>


class ExampleBlueprint : public DF2D::Engine::GameObject
{
public:
	ExampleBlueprint(DF2D::Core::Vector2F startPos);
};