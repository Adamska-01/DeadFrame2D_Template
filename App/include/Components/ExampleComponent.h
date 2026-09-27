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

	/** @brief Where in its swing the object starts, so several of them do not move as one. */
	float phase;

	/** @brief Whether a caller placed this object, rather than it keeping where it was spawned. */
	bool hasHomePosition = false;


public:
	ExampleComponent(float amplitude, float frequency, float rotationSpeed, float phase = 0.0f);

	virtual ~ExampleComponent() override = default;


	virtual void Init() override;

	virtual void Start() override;

	virtual void Update(float deltaTime) override;

	virtual void Draw() override;


	/** @brief How far the object swings to either side of where it started, in pixels. */
	void SetAmplitude(float value);

	/** @brief How many swings it makes per second. */
	void SetFrequency(float value);

	/** @brief Degrees per second, signed: a negative value spins the other way. */
	void SetRotationSpeed(float value);

	/** @brief Moves the point the object swings around, for a caller that re-arranges the scene. */
	void SetHomePosition(const DF2D::Core::Vector2F& value);

	float GetAmplitude() const;

	float GetFrequency() const;

	float GetRotationSpeed() const;
};