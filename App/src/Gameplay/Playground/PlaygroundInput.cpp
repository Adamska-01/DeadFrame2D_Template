#include "Gameplay/Playground/PlaygroundInput.h"
#include <Core/Context/Systems/Input/Actions/InputActionView.h>
#include <Engine/ECS/Component/Input/PlayerInput.h>
#include <utility>


using namespace DF2D::Core;
using namespace DF2D::Engine;


namespace
{
	/** @brief Input Y points up, world Y points down. */
	Vector2F ReadDirection(const InputActionView& action)
	{
		auto value = action.IsCancelled() ? Vector2F::Zero : action.ReadValue<Vector2F>();

		return Vector2F(value.x, -value.y);
	}

	float ReadAmount(const InputActionView& action)
	{
		return action.IsCancelled() ? 0.0f : action.ReadValue<float>();
	}
}


void PlaygroundInput::OnMove(const InputActionView& action)
{
	move = ReadDirection(action);
}

void PlaygroundInput::OnLook(const InputActionView& action)
{
	look = ReadDirection(action);
}

void PlaygroundInput::OnPoint(const InputActionView& action)
{
	pointer = action.ReadValue<Vector2F>();
}

void PlaygroundInput::OnFire(const InputActionView& action)
{
	if (action.IsStarted())
	{
		isFireDown = true;
		hasUnusedFirePress = true;
	}
	else if (action.IsCancelled())
	{
		isFireDown = false;
	}
}

void PlaygroundInput::OnFireAimed(const InputActionView& action)
{
	if (action.IsStarted())
	{
		isAimedFireDown = true;
	}
	else if (action.IsCancelled())
	{
		isAimedFireDown = false;
	}
}

void PlaygroundInput::OnPulse(const InputActionView& action)
{
	if (action.IsStarted())
	{
		hasUnusedPulsePress = true;
	}
}

void PlaygroundInput::OnBoost(const InputActionView& action)
{
	boost = ReadAmount(action);
}

void PlaygroundInput::OnGrip(const InputActionView& action)
{
	grip = ReadAmount(action);
}

void PlaygroundInput::Register(
	const ComponentHandle<PlayerInput>& playerInput,
	const ComponentHandleBase& listener)
{
	if (playerInput == nullptr)
		return;

	auto subscribe = [&](const char* map, const char* name, void (PlaygroundInput::*handler)(const InputActionView&))
	{
		playerInput->RegisterAction(map, name, listener, [this, handler](const InputActionView& action) { (this->*handler)(action); });
	};

	subscribe("Default", "Move", &PlaygroundInput::OnMove);
	subscribe("Default", "Look", &PlaygroundInput::OnLook);
	subscribe("Default", "Point", &PlaygroundInput::OnPoint);
	subscribe("Playground", "Fire", &PlaygroundInput::OnFire);
	subscribe("Playground", "FireAimed", &PlaygroundInput::OnFireAimed);
	subscribe("Playground", "Pulse", &PlaygroundInput::OnPulse);
	subscribe("Playground", "Boost", &PlaygroundInput::OnBoost);
	subscribe("Playground", "Grip", &PlaygroundInput::OnGrip);

	playerInput->EnableActionMap("Default");
	playerInput->EnableActionMap("Playground");
}

Vector2F PlaygroundInput::GetMove() const
{
	return move;
}

Vector2F PlaygroundInput::GetLook() const
{
	return look;
}

Vector2F PlaygroundInput::GetPointer() const
{
	return pointer;
}

float PlaygroundInput::GetBoost() const
{
	return boost;
}

float PlaygroundInput::GetGrip() const
{
	return grip;
}

bool PlaygroundInput::IsFireDown() const
{
	return isFireDown;
}

bool PlaygroundInput::IsAimedFireDown() const
{
	return isAimedFireDown;
}

bool PlaygroundInput::ConsumeFirePress()
{
	return std::exchange(hasUnusedFirePress, false);
}

bool PlaygroundInput::ConsumePulsePress()
{
	return std::exchange(hasUnusedPulsePress, false);
}