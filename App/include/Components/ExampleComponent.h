#pragma once
#include <Core/Math/Vector2.h>
#include <Engine/ECS/Entity/Component/Core/GameComponent.h>
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>


namespace DF2D::Engine
{
	class Transform;
}


class ExampleComponent : public DF2D::Engine::GameComponent
{
	TYPE_INFO(ExampleComponent, DF2D::Engine::GameComponent);


private:
	DF2D::Engine::ComponentHandle<DF2D::Engine::Transform> transform;

	DF2D::Core::Vector2F initialPosition;

	float timeAccumulator;

	float amplitude;

	float frequency;

	float rotationSpeed;


public:
	ExampleComponent(float amplitude, float frequency, float rotationSpeed);

	virtual ~ExampleComponent() override = default;


	virtual void Init() override;

	virtual void Start() override;

	virtual void Update(float deltaTime) override;

	virtual void Draw() override;
};