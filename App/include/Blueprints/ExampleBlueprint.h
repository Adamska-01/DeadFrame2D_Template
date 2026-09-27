#pragma once
#include "Components/ExampleComponent.h"
#include <Core/Math/Vector2.h>
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>
#include <Engine/ECS/Entity/Object/Core/GameObject.h>


/**
 * @brief A reusable blueprint bundling a sprite with its motion component.
 *
 * The motion component is exposed so scenes can configure the instance at runtime.
 */
class ExampleBlueprint : public DF2D::Engine::GameObject
{
private:
	DF2D::Engine::ComponentHandle<ExampleComponent> motion;


public:
	ExampleBlueprint(DF2D::Core::Vector2F startPos, float phase = 0.0f);


	DF2D::Engine::ComponentHandle<ExampleComponent> GetMotion() const;
};