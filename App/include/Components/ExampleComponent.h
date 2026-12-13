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

	/** @brief Centre of the swing, relative to the parent. */
	DF2D::Core::Vector2F initialPosition;

	float timeAccumulator;

	float amplitude;

	float frequency;

	float rotationSpeed;

	/** @brief Starting point in the swing, so instances don't move in step. */
	float phase;


public:
	ExampleComponent(float amplitude, float frequency, float rotationSpeed, float phase = 0.0f);

	virtual ~ExampleComponent() override = default;


	virtual void Init() override;

	virtual void Start() override;

	virtual void Update(float deltaTime) override;

	virtual void Draw() override;


	/** @brief How far it swings to each side. */
	void SetAmplitude(float value);

	/** @brief Swings per second. */
	void SetFrequency(float value);

	/** @brief Degrees per second. Negative spins the other way. */
	void SetRotationSpeed(float value);

	float GetAmplitude() const;

	float GetFrequency() const;

	float GetRotationSpeed() const;
};