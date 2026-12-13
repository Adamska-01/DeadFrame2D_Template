#pragma once
#include "Components/Input/DiscoveryBarComponent.h"
#include "Data/Input/PlaygroundBounds.h"
#include "Data/Input/SlingState.h"
#include "Gameplay/Playground/PlaygroundInput.h"
#include "Gameplay/Playground/ShotPool.h"
#include "Gameplay/Playground/TargetField.h"
#include <array>
#include <Core/Math/Vector2.h>
#include <Engine/ECS/Component/Particles/ParticleEmitter.h>
#include <Engine/ECS/Entity/Component/Core/GameComponent.h>
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>
#include <Engine/ECS/Entity/Object/Handle/ObjectHandle.h>


namespace DF2D::Engine
{
	class PlayerInput;
}


/**
 * @brief The play area of the Input showcase: move an orb and pop targets.
 *
 * Ram them, shoot them, pulse them, or pull the orb back and let go.
 */
class PlaygroundComponent : public DF2D::Engine::GameComponent
{
	TYPE_INFO(PlaygroundComponent, DF2D::Engine::GameComponent);


private:
	static constexpr size_t SLING_DOT_COUNT = 9;


	PlaygroundBounds bounds;

	/** @brief Half the render target, used to turn the pointer into world coordinates. */
	DF2D::Core::Vector2F screenCenter;

	DF2D::Engine::ComponentHandle<DiscoveryBarComponent> discoveries;

	PlaygroundInput input;

	ShotPool shots;

	TargetField targets;

	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> orb;

	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> aimDot;

	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> reticle;

	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> pulseRing;

	std::array<DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>, SLING_DOT_COUNT> slingDots;

	DF2D::Engine::ComponentHandle<DF2D::Engine::ParticleEmitter> orbTrail;

	DF2D::Engine::ComponentHandle<DF2D::Engine::ParticleEmitter> pulseBurst;

	DF2D::Core::Vector2F position;

	DF2D::Core::Vector2F velocity;

	float shotCooldown = 0.0f;

	float pulseTime = 0.0f;

	SlingState sling = SlingState::NONE;


	void BuildVisuals();

	void Drive(float deltaTime);

	void BounceOffEdges();

	/** @brief Handles the slingshot, aiming and firing. */
	void Aim(float deltaTime);

	/** @brief By pressing fire on the orb, or squeezing the left trigger. */
	void TryGrab(const DF2D::Core::Vector2F& pointer, bool isPointerInside);

	/** @brief Launches the orb back from where it was pulled. A longer pull goes further. */
	void TryRelease(const DF2D::Core::Vector2F& pull);

	/** @return The aim direction, or zero when not aiming. */
	DF2D::Core::Vector2F AimAndFire(const DF2D::Core::Vector2F& pointer, bool isPointerInside);

	void PlaceAimMarkers(
		const DF2D::Core::Vector2F& aim,
		const DF2D::Core::Vector2F& pointer,
		bool isPointerInside,
		const DF2D::Core::Vector2F& pull);

	void Fire(const DF2D::Core::Vector2F& direction);

	void Pulse();

	void Discover(Discovery discovery);

	/** @brief The left trigger is squeezed enough to hold the orb. */
	bool IsGripping() const;


public:
	PlaygroundComponent(
		const PlaygroundBounds& bounds,
		const DF2D::Core::Vector2F& screenCenter,
		const DF2D::Engine::ComponentHandle<DiscoveryBarComponent>& discoveries);


	virtual void Update(float deltaTime) override;


	void Build(const DF2D::Engine::ComponentHandle<DF2D::Engine::PlayerInput>& playerInput);
};