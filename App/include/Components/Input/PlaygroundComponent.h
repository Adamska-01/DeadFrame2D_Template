#pragma once
#include "Components/Input/DiscoveryBarComponent.h"
#include <array>
#include <Core/Math/Vector2.h>
#include <Engine/ECS/Component/Particles/ParticleEmitter.h>
#include <Engine/ECS/Component/Rendering/SpriteRenderer.h>
#include <Engine/ECS/Entity/Component/Core/GameComponent.h>
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>
#include <Engine/ECS/Entity/Object/Handle/ObjectHandle.h>
#include <random>


namespace DF2D::Core
{
	class InputActionView;
}

namespace DF2D::Engine
{
	class PlayerInput;
}


/**
 * @brief The toy at the top of the Input showcase: an orb to drive around, and targets to pop with it.
 *
 * Targets can be rammed, shot or caught in a pulse. Driving comes from the "Move" input action, aiming from "Look"
 * and "Point", and so on, so every device bound to them works without this component knowing which one
 * was used. It reads nothing from the devices themselves: the engine's "Default" map gives it Move, Look and Point, and the application's own
 * "Playground" map gives it Fire, Pulse, Boost and Grip.
 */
class PlaygroundComponent : public DF2D::Engine::GameComponent
{
	TYPE_INFO(PlaygroundComponent, DF2D::Engine::GameComponent);


public:
	/** @brief The playable rectangle, in world coordinates. */
	struct Bounds
	{
		DF2D::Core::Vector2F min;

		DF2D::Core::Vector2F max;
	};


private:
	static constexpr size_t SLING_DOTS = 9;
	static constexpr size_t SHOTS = 24;
	static constexpr size_t TARGETS = 6;

	struct Shot
	{
		DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> object;

		DF2D::Core::Vector2F position;

		DF2D::Core::Vector2F velocity;

		bool isFlying = false;
	};

	struct Target
	{
		DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> object;

		DF2D::Core::Vector2F position;

		/** @brief Above zero while popped and waiting to come back. */
		float respawnTime = 0.0f;
	};


	Bounds bounds;

	/** @brief Half the render target: what separates the mouse position from world coordinates. */
	DF2D::Core::Vector2F screenCenter;

	DF2D::Engine::ComponentHandle<DiscoveryBarComponent> discoveries;

	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> orb;

	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> aimDot;

	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> reticle;

	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> pulseRing;

	std::array<DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>, SLING_DOTS> slingDots;

	std::array<Shot, SHOTS> shots;

	std::array<Target, TARGETS> targets;

	DF2D::Engine::ComponentHandle<DF2D::Engine::ParticleEmitter> orbTrail;

	DF2D::Engine::ComponentHandle<DF2D::Engine::ParticleEmitter> targetBurst;

	DF2D::Engine::ComponentHandle<DF2D::Engine::ParticleEmitter> pulseBurst;

	DF2D::Core::Vector2F position;

	DF2D::Core::Vector2F velocity;

	/** @brief Last value of the Move action, with y pointing down as the world does. */
	DF2D::Core::Vector2F moveInput;

	/** @brief Fixed seed: targets turn up in the same places every visit. */
	std::minstd_rand random;

	float shotCooldown = 0.0f;

	float pulseTime = 0.0f;

	bool pulseRequested = false;

	/** @brief Last value of the Look action (the right stick), with y pointing down as the world does. */
	DF2D::Core::Vector2F lookInput;

	/** @brief Where the pointer is, in window pixels with the origin top left. */
	DF2D::Core::Vector2F pointerInput;

	/** @brief 0 to 1: Shift or how far the right trigger is squeezed. */
	float boostInput = 0.0f;

	/** @brief 0 to 1: how far the left trigger is squeezed. */
	float gripInput = 0.0f;

	/** @brief The fire button is down. */
	bool isFireDown = false;

	/** @brief RB is down: fire along wherever the right stick aims. */
	bool isAimedFireDown = false;

	/** @brief The fire button went down since the last Aim, and nothing has used that press yet. */
	bool wasFirePressed = false;

	/** @brief What is holding the orb back for a slingshot, if anything. */
	enum class Sling
	{
		NONE,

		MOUSE,

		PAD
	};

	Sling sling = Sling::NONE;


	void BuildVisuals();

	void OnMove(const DF2D::Core::InputActionView& action);

	void OnPulse(const DF2D::Core::InputActionView& action);

	void OnLook(const DF2D::Core::InputActionView& action);

	void OnPoint(const DF2D::Core::InputActionView& action);

	void OnFire(const DF2D::Core::InputActionView& action);

	void OnFireAimed(const DF2D::Core::InputActionView& action);

	void OnBoost(const DF2D::Core::InputActionView& action);

	void OnGrip(const DF2D::Core::InputActionView& action);

	void Drive(float deltaTime);

	/** @brief Mouse, right stick and left trigger: slingshot, aiming and firing. */
	void Aim(float deltaTime);

	void Fire(const DF2D::Core::Vector2F& direction);

	void Pulse();

	void UpdateShots(float deltaTime);

	void UpdateTargets(float deltaTime);

	void Pop(Target& target);

	DF2D::Core::Vector2F RandomPoint();


public:
	PlaygroundComponent(
		const Bounds& bounds,
		const DF2D::Core::Vector2F& screenCenter,
		const DF2D::Engine::ComponentHandle<DiscoveryBarComponent>& discoveries);


	/** @brief Builds the orb, targets and effects, and subscribes to the actions. */
	void Build(const DF2D::Engine::ComponentHandle<DF2D::Engine::PlayerInput>& playerInput);

	virtual void Update(float deltaTime) override;
};