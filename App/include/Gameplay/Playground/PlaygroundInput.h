#pragma once
#include <Core/Math/Vector2.h>
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>


namespace DF2D::Core
{
	class InputActionView;
}

namespace DF2D::Engine
{
	class PlayerInput;
}


/**
 * @brief Current state of the playground's controls.
 *
 * Reads input actions, not devices, so keyboard, mouse and controller all work. "Move", "Look" and
 * "Point" come from the engine's "Default" map, the rest from PlaygroundControls.json.
 * Y points down.
 */
class PlaygroundInput
{
private:
	DF2D::Core::Vector2F move;

	DF2D::Core::Vector2F look;

	DF2D::Core::Vector2F pointer;

	float boost = 0.0f;

	float grip = 0.0f;

	bool isFireDown = false;

	bool isAimedFireDown = false;

	bool hasUnusedFirePress = false;

	bool hasUnusedPulsePress = false;


	void OnMove(const DF2D::Core::InputActionView& action);

	void OnLook(const DF2D::Core::InputActionView& action);

	void OnPoint(const DF2D::Core::InputActionView& action);

	void OnFire(const DF2D::Core::InputActionView& action);

	void OnFireAimed(const DF2D::Core::InputActionView& action);

	void OnPulse(const DF2D::Core::InputActionView& action);

	void OnBoost(const DF2D::Core::InputActionView& action);

	void OnGrip(const DF2D::Core::InputActionView& action);


public:
	/**
	 * @brief Subscribes to the actions and enables their maps.
	 *
	 * @param listener: Owner of this object. The subscriptions last as long as it does.
	 */
	void Register(
		const DF2D::Engine::ComponentHandle<DF2D::Engine::PlayerInput>& playerInput,
		const DF2D::Engine::ComponentHandleBase& listener);


	DF2D::Core::Vector2F GetMove() const;

	/** @brief The right stick. */
	DF2D::Core::Vector2F GetLook() const;

	/** @brief Pointer position in window pixels, from the top left. */
	DF2D::Core::Vector2F GetPointer() const;

	/** @brief 0 to 1: Shift, or the right trigger. */
	float GetBoost() const;

	/** @brief 0 to 1: the left trigger. */
	float GetGrip() const;

	bool IsFireDown() const;

	/** @brief RB is held: fire where the right stick aims. */
	bool IsAimedFireDown() const;

	/** @brief True once per press of fire. */
	bool ConsumeFirePress();

	/** @brief True once per press of pulse. */
	bool ConsumePulsePress();
};