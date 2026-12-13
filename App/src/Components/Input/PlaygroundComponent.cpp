#include "Components/Input/PlaygroundComponent.h"
#include "Gameplay/Playground/PlaygroundVisuals.h"
#include <algorithm>
#include <Core/Math/Color.h>
#include <Engine/ECS/Component/Input/PlayerInput.h>
#include <Engine/ECS/Component/Transform.h>


using namespace DF2D::Core;
using namespace DF2D::Engine;


namespace
{
	constexpr int ORB_SIZE = 46;

	constexpr int AIM_SIZE = 12;

	constexpr int RETICLE_SIZE = 40;

	constexpr int SLING_DOT_SIZE = 10;

	constexpr float ACCELERATION = 2600.0f;

	constexpr float BOOST = 2.2f;

	constexpr float DRAG = 4.0f;

	constexpr float GRAB_RADIUS = 56.0f;

	constexpr float SLING_STRENGTH = 7.0f;

	/** @brief How far the right stick must be pushed to aim. */
	constexpr float FIRE_DEADZONE = 0.4f;

	/** @brief How far the left trigger must be squeezed to hold the orb. */
	constexpr float GRIP_THRESHOLD = 0.3f;

	/** @brief How far a full stick pulls the orb. */
	constexpr float PAD_PULL_RANGE = 260.0f;

	constexpr float SHOT_INTERVAL = 0.14f;

	constexpr float PULSE_RADIUS = 220.0f;

	constexpr float PULSE_SECONDS = 0.3f;

	const Color AMBER{ 0xe0, 0xa0, 0x30, 255 };

	const Color BLUE{ 0x5a, 0xc8, 0xfa, 255 };

	const Color WHITE{ 0xf4, 0xf4, 0xf8, 255 };
}


PlaygroundComponent::PlaygroundComponent(
	const PlaygroundBounds& bounds,
	const Vector2F& screenCenter,
	const ComponentHandle<DiscoveryBarComponent>& discoveries)
	: bounds(bounds),
	screenCenter(screenCenter),
	discoveries(discoveries),
	shots(bounds),
	targets(bounds),
	position((bounds.min + bounds.max) * 0.5f)
{
}

void PlaygroundComponent::BuildVisuals()
{
	using namespace PlaygroundVisuals;

	orb = CreateSprite(CreateDiscTexture(ORB_SIZE, AMBER), ORB_SIZE, 2);
	aimDot = CreateSprite(CreateDiscTexture(AIM_SIZE, WHITE), AIM_SIZE, 3);
	reticle = CreateSprite(CreateDiscTexture(RETICLE_SIZE, BLUE, 3.0f), RETICLE_SIZE, 3);

	auto ringSize = static_cast<int>(PULSE_RADIUS * 2.0f);
	pulseRing = CreateSprite(CreateDiscTexture(ringSize, BLUE, 5.0f), ringSize, 1);

	auto slingTexture = CreateDiscTexture(SLING_DOT_SIZE, WHITE);

	for (auto& dot : slingDots)
	{
		dot = CreateSprite(slingTexture, SLING_DOT_SIZE, 1);
	}

	shots.Build(position);
	targets.Build(position);

	orbTrail = CreateEmitter(AMBER, 60.0f, 20.0f, 22.0f, 0.5f);
	pulseBurst = CreateEmitter(BLUE, 0.0f, 420.0f, 16.0f, 0.5f);
}

void PlaygroundComponent::Drive(float deltaTime)
{
	// The action already limits the length and removes stick drift
	auto direction = input.GetMove();
	auto strength = direction.Magnitude();

	if (strength > 0.0f)
	{
		auto heading = direction * (1.0f / strength);
		auto boost = 1.0f + (BOOST - 1.0f) * input.GetBoost();

		velocity += heading * (ACCELERATION * strength * boost * deltaTime);

		Discover(Discovery::MOVE);

		if (input.GetBoost() > 0.2f)
		{
			Discover(Discovery::BOOST);
		}
	}

	velocity *= std::max(0.0f, 1.0f - DRAG * deltaTime);
	position += velocity * deltaTime;

	BounceOffEdges();

	if (orbTrail != nullptr)
	{
		orbTrail->GetGameObject()->GetTransform()->SetWorldPosition(position);
	}

	PlaygroundVisuals::SetEmitting(orbTrail, velocity.Magnitude() > 60.0f);
}

void PlaygroundComponent::BounceOffEdges()
{
	auto margin = ORB_SIZE * 0.5f;

	if (position.x < bounds.min.x + margin || position.x > bounds.max.x - margin)
	{
		velocity.x = -velocity.x * 0.7f;
	}

	if (position.y < bounds.min.y + margin || position.y > bounds.max.y - margin)
	{
		velocity.y = -velocity.y * 0.7f;
	}

	position.x = std::clamp(position.x, bounds.min.x + margin, bounds.max.x - margin);
	position.y = std::clamp(position.y, bounds.min.y + margin, bounds.max.y - margin);
}

void PlaygroundComponent::Aim(float deltaTime)
{
	auto pointer = input.GetPointer() - screenCenter;
	auto isInside = pointer.x > bounds.min.x && pointer.x < bounds.max.x
		&& pointer.y > bounds.min.y && pointer.y < bounds.max.y;

	TryGrab(pointer, isInside);

	// Pull towards the pointer, or as far as the stick is pushed
	auto pull = sling == SlingState::PAD ? position + input.GetLook() * PAD_PULL_RANGE : pointer;

	TryRelease(pull);

	shotCooldown = std::max(0.0f, shotCooldown - deltaTime);

	auto aim = AimAndFire(pointer, isInside);

	PlaceAimMarkers(aim, pointer, isInside, pull);
}

void PlaygroundComponent::TryGrab(const Vector2F& pointer, bool isPointerInside)
{
	// Used up even if it misses, so holding the button only grabs once
	auto isFirePressed = input.ConsumeFirePress();

	if (sling != SlingState::NONE)
		return;

	if (isFirePressed && isPointerInside && (pointer - position).Magnitude() < GRAB_RADIUS)
	{
		sling = SlingState::MOUSE;
	}
	else if (IsGripping())
	{
		sling = SlingState::PAD;
	}
}

void PlaygroundComponent::TryRelease(const Vector2F& pull)
{
	if (sling == SlingState::NONE)
		return;

	auto isHolding = sling == SlingState::MOUSE ? input.IsFireDown() : IsGripping();

	if (isHolding)
		return;

	velocity = (position - pull) * SLING_STRENGTH;
	sling = SlingState::NONE;

	if (velocity.Magnitude() > 200.0f)
	{
		Discover(Discovery::SLING);
	}
}

Vector2F PlaygroundComponent::AimAndFire(const Vector2F& pointer, bool isPointerInside)
{
	if (sling != SlingState::NONE)
		return Vector2F::Zero;

	// Fires at the pointer with the mouse, or along the right stick with RB.
	// The stick alone only aims.
	auto aim = Vector2F::Zero;
	auto isFiring = false;

	if (isPointerInside && input.IsFireDown())
	{
		aim = pointer - position;
		isFiring = true;
	}
	else if (input.GetLook().Magnitude() > FIRE_DEADZONE)
	{
		aim = input.GetLook();
		isFiring = input.IsAimedFireDown();
	}

	if (aim.Magnitude() <= 0.0f)
		return Vector2F::Zero;

	aim = aim * (1.0f / aim.Magnitude());

	if (isFiring && shotCooldown <= 0.0f)
	{
		Fire(aim);
	}

	return aim;
}

void PlaygroundComponent::PlaceAimMarkers(
	const Vector2F& aim,
	const Vector2F& pointer,
	bool isPointerInside,
	const Vector2F& pull)
{
	using namespace PlaygroundVisuals;

	auto isAiming = aim.Magnitude() > 0.0f;

	Place(aimDot, position + aim * (ORB_SIZE * 0.5f + 12.0f), isAiming ? 1.0f : 0.0f);

	// Shrinks while firing, hidden outside the playground
	auto reticleScale = input.IsFireDown() ? 0.75f : 1.0f;

	Place(reticle, pointer, isPointerInside ? reticleScale : 0.0f);

	for (size_t i = 0; i < slingDots.size(); ++i)
	{
		auto along = static_cast<float>(i + 1) / static_cast<float>(slingDots.size());
		auto scale = sling != SlingState::NONE ? 1.3f - along * 0.7f : 0.0f;

		Place(slingDots[i], position + (pull - position) * along, scale);
	}
}

void PlaygroundComponent::Fire(const Vector2F& direction)
{
	if (!shots.Fire(position + direction * (ORB_SIZE * 0.5f), direction))
		return;

	shotCooldown = SHOT_INTERVAL;

	Discover(Discovery::SHOOT);
}

void PlaygroundComponent::Pulse()
{
	pulseTime = PULSE_SECONDS;

	PlaygroundVisuals::BurstAt(pulseBurst, position, 90);
	targets.PopAll(position, PULSE_RADIUS);

	Discover(Discovery::PULSE);
}

void PlaygroundComponent::Discover(Discovery discovery)
{
	if (discoveries != nullptr)
	{
		discoveries->Report(discovery);
	}
}

bool PlaygroundComponent::IsGripping() const
{
	return input.GetGrip() > GRIP_THRESHOLD;
}

void PlaygroundComponent::Update(float deltaTime)
{
	Drive(deltaTime);
	Aim(deltaTime);

	if (input.ConsumePulsePress())
	{
		Pulse();
	}

	shots.Update(deltaTime, targets);
	targets.Update(deltaTime, position);

	pulseTime = std::max(0.0f, pulseTime - deltaTime);

	// The ring grows to the pulse's reach, then hides
	auto ringScale = pulseTime > 0.0f ? 1.0f - 0.85f * (pulseTime / PULSE_SECONDS) : 0.0f;

	PlaygroundVisuals::Place(pulseRing, position, ringScale);
	PlaygroundVisuals::Place(orb, position);
}

void PlaygroundComponent::Build(const ComponentHandle<PlayerInput>& playerInput)
{
	BuildVisuals();

	input.Register(playerInput, ComponentHandle<PlaygroundComponent>::SafeCast(GetHandle()));
}