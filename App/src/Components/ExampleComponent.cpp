#include "Components/ExampleComponent.h"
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
	initialPosition = transform->GetWorldPosition();
}

void ExampleComponent::Update(float deltaTime)
{
	timeAccumulator += deltaTime;
	timeAccumulator = std::fmod(timeAccumulator, 1000.0f);

	transform->RotateByDegrees(rotationSpeed * deltaTime);

	auto offset = std::sin(timeAccumulator * MathConstants::PI_f * frequency + phase) * amplitude;

	transform->SetWorldPosition(Vector2F(initialPosition.x + offset, initialPosition.y));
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

void ExampleComponent::SetHomePosition(const Vector2F& value)
{
	initialPosition = value;

	// Moved now rather than on the next swing, so a re-arrangement is not visible as a lurch.
	if (transform != nullptr)
	{
		transform->SetWorldPosition(value);
	}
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