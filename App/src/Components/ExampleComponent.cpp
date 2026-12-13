#include "Components/ExampleComponent.h"
#include <cmath>
#include <Constants/MathConstants.h>
#include <Engine/ECS/Component/Transform.h>
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <Utilities/Debugging/Guards.h>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Utilities;
using namespace DF2D::Constants;


ExampleComponent::ExampleComponent(float amplitude, float frequency, float rotationSpeed, float phase)
	: initialPosition(Vector2F::Zero),
	timeAccumulator(0.0f),
	amplitude(amplitude),
	frequency(frequency),
	rotationSpeed(rotationSpeed),
	phase(phase)
{
}

void ExampleComponent::Init()
{
	transform = Guard::AgainstNullAssignment(GetGameObject()->GetTransform(), NAME_OF(transform));
}

void ExampleComponent::Start()
{
	initialPosition = transform->GetLocalPosition();
}

void ExampleComponent::Update(float deltaTime)
{
	timeAccumulator += deltaTime;
	timeAccumulator = std::fmod(timeAccumulator, 1000.0f);

	transform->RotateByDegrees(rotationSpeed * deltaTime);

	auto offset = std::sin(timeAccumulator * MathConstants::PI_f * frequency + phase) * amplitude;

	// X stays put, so instances remain aligned
	transform->SetLocalPosition(Vector2F(initialPosition.x, initialPosition.y + offset));
}

void ExampleComponent::Draw()
{
}

void ExampleComponent::SetAmplitude(float value)
{
	amplitude = value;
}

void ExampleComponent::SetFrequency(float value)
{
	frequency = value;
}

void ExampleComponent::SetRotationSpeed(float value)
{
	rotationSpeed = value;
}

float ExampleComponent::GetAmplitude() const
{
	return amplitude;
}

float ExampleComponent::GetFrequency() const
{
	return frequency;
}

float ExampleComponent::GetRotationSpeed() const
{
	return rotationSpeed;
}