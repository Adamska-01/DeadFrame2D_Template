#include "Components/Input/PlaygroundComponent.h"
#include <algorithm>
#include <cmath>
#include <Constants/Rendering/DefaultSortOrders.h>
#include <Core/Context/Systems/Graphics/TextureManager.h>
#include <Core/Context/Systems/Input/Actions/InputActionView.h>
#include <cstdint>
#include <Data/Components/Particles/ParticleEmitterProperties.h>
#include <Engine/ECS/Component/Input/PlayerInput.h>
#include <Engine/ECS/Component/Transform.h>
#include <Engine/ECS/System/Scene/SceneManager.h>
#include <string>
#include <string_view>
#include <vector>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Data;
using namespace DF2D::Constants;


namespace
{
	constexpr std::string_view PARTICLE_TEXTURE = "App/Assets/Particles/dot.png";

	constexpr int ORB_SIZE = 46;
	constexpr int AIM_SIZE = 12;
	constexpr int RETICLE_SIZE = 40;
	constexpr float ACCELERATION = 2600.0f;
	constexpr float BOOST = 2.2f;
	constexpr float DRAG = 4.0f;
	constexpr float GRAB_RADIUS = 56.0f;
	constexpr float SLING_STRENGTH = 7.0f;
	/** @brief The right stick fires only when pushed on purpose. */
	constexpr float FIRE_DEADZONE = 0.4f;

	/** @brief How far the left trigger must be squeezed to count as holding the orb. */
	constexpr float GRIP_THRESHOLD = 0.3f;

	/** @brief How far from the orb the right stick pulls it when pushed all the way. */
	constexpr float PAD_PULL_RANGE = 260.0f;
	constexpr float SHOT_SPEED = 950.0f;
	constexpr float SHOT_INTERVAL = 0.14f;
	constexpr int SHOT_SIZE = 12;
	constexpr int TARGET_SIZE = 34;
	constexpr float TARGET_RESPAWN_SECONDS = 1.5f;
	constexpr float PULSE_RADIUS = 220.0f;
	constexpr float PULSE_SECONDS = 0.3f;

	const Color AMBER{ 0xe0, 0xa0, 0x30, 255 };
	const Color BLUE{ 0x5a, 0xc8, 0xfa, 255 };
	const Color WHITE{ 0xf4, 0xf4, 0xf8, 255 };
	const Color CORAL{ 0xf0, 0x6a, 0x6a, 255 };


	/** @brief A soft-edged disc, or a ring of the given thickness. */
	std::string MakeDisc(int size, const Color& color, float thickness = 0.0f)
	{
		std::vector<uint8_t> pixels(static_cast<size_t>(size) * size * 4);

		auto radius = size * 0.5f;

		for (auto y = 0; y < size; ++y)
		{
			for (auto x = 0; x < size; ++x)
			{
				auto distance = std::hypot(x + 0.5f - radius, y + 0.5f - radius);
				auto coverage = std::clamp(radius - distance, 0.0f, 1.0f);

				if (thickness > 0.0f)
				{
					coverage *= std::clamp(distance - (radius - thickness), 0.0f, 1.0f);
				}

				auto offset = static_cast<size_t>(y * size + x) * 4;
				pixels[offset + 0] = color.r;
				pixels[offset + 1] = color.g;
				pixels[offset + 2] = color.b;
				pixels[offset + 3] = static_cast<uint8_t>(coverage * 255.0f);
			}
		}

		return SceneManager::GetCoreContext().textureManager->RegisterGeneratedTexture(pixels, Vector2I(size, size));
	}

	ObjectHandle<GameObject> CreateSprite(const std::string& texture, int size, int sortOffset)
	{
		auto object = GameObject::Instantiate<GameObject>();

		auto sprite = object->AddComponent<SpriteRenderer>(texture);
		sprite->SetDrawSize(Vector2I(size, size));
		sprite->SetSortOrder(sprite->GetSortOrder() + sortOffset);

		return object;
	}

	/** @brief A continuous trail, or with no emission rate an emitter that only bursts. */
	ComponentHandle<ParticleEmitter> CreateEmitter(const Color& color, float rate, float speed, float size, float lifetime)
	{
		auto fade = color;
		fade.a = 0;

		auto properties = ParticleEmitterProperties
		{
			.texturePath = PARTICLE_TEXTURE,
			.emissionRate = rate,
			.burstCount = 0,
			.maxParticles = 600,
			.playOnStart = rate > 0.0f,
			.directionSpread = 360.0f,
			.startSpeedMin = speed * 0.3f,
			.startSpeedMax = speed,
			.lifetimeMin = lifetime * 0.6f,
			.lifetimeMax = lifetime,
			.startSizeMin = size * 0.5f,
			.startSizeMax = size,
			.endSizeMultiplier = 0.2f,
			.startColor = color,
			.endColor = fade,
			.damping = 1.5f,
			.blendMode = BlendMode::ADDITIVE
		};

		return GameObject::Instantiate<GameObject>()->AddComponent<ParticleEmitter>(properties);
	}

	void BurstAt(const ComponentHandle<ParticleEmitter>& emitter, const Vector2F& position, int count)
	{
		if (emitter == nullptr)
			return;

		emitter->GetGameObject()->GetTransform()->SetWorldPosition(position);
		emitter->Burst(count);
	}

	void SetEmitting(const ComponentHandle<ParticleEmitter>& emitter, bool emitting)
	{
		if (emitter == nullptr || emitter->IsPlaying() == emitting)
			return;

		if (emitting)
		{
			emitter->Play();
		}
		else
		{
			emitter->Stop();
		}
	}

	void Place(const ObjectHandle<GameObject>& object, const Vector2F& position, float scale = 1.0f)
	{
		if (object == nullptr)
			return;

		object->GetTransform()->SetWorldPosition(position);
		object->GetTransform()->SetLocalScale({ scale, scale });
	}
}


PlaygroundComponent::PlaygroundComponent(
	const Bounds& bounds,
	const Vector2F& screenCenter,
	const ComponentHandle<DiscoveryBarComponent>& discoveries)
	: bounds(bounds),
	screenCenter(screenCenter),
	discoveries(discoveries),
	position((bounds.min + bounds.max) * 0.5f)
{
}

void PlaygroundComponent::BuildVisuals()
{
	orb = CreateSprite(MakeDisc(ORB_SIZE, AMBER), ORB_SIZE, 2);
	aimDot = CreateSprite(MakeDisc(AIM_SIZE, WHITE), AIM_SIZE, 3);
	reticle = CreateSprite(MakeDisc(RETICLE_SIZE, BLUE, 3.0f), RETICLE_SIZE, 3);

	auto ringSize = static_cast<int>(PULSE_RADIUS * 2.0f);
	pulseRing = CreateSprite(MakeDisc(ringSize, BLUE, 5.0f), ringSize, 1);

	auto slingTexture = MakeDisc(10, WHITE);

	for (auto& dot : slingDots)
	{
		dot = CreateSprite(slingTexture, 10, 1);
	}

	auto shotTexture = MakeDisc(SHOT_SIZE, BLUE);

	for (auto& shot : shots)
	{
		shot.object = CreateSprite(shotTexture, SHOT_SIZE, 1);
		Place(shot.object, position, 0.0f);
	}

	auto targetTexture = MakeDisc(TARGET_SIZE, CORAL, 7.0f);

	for (auto& target : targets)
	{
		target.object = CreateSprite(targetTexture, TARGET_SIZE, 0);
		target.position = RandomPoint();
		Place(target.object, target.position);
	}

	orbTrail = CreateEmitter(AMBER, 60.0f, 20.0f, 22.0f, 0.5f);
	targetBurst = CreateEmitter(CORAL, 0.0f, 260.0f, 18.0f, 0.6f);
	pulseBurst = CreateEmitter(BLUE, 0.0f, 420.0f, 16.0f, 0.5f);
}

void PlaygroundComponent::Build(const ComponentHandle<PlayerInput>& playerInput)
{
	BuildVisuals();

	if (playerInput == nullptr)
		return;

	auto self = ComponentHandle<PlaygroundComponent>::SafeCast(GetHandle());

	// Everything below comes in through actions: "Default" is the engine's own map, "Playground" is added by
	// this application (App/Assets/Input/PlaygroundControls.json).
	playerInput->RegisterAction("Default", "Move", self, [this](const InputActionView& action) { OnMove(action); });
	playerInput->RegisterAction("Default", "Look", self, [this](const InputActionView& action) { OnLook(action); });
	playerInput->RegisterAction("Default", "Point", self, [this](const InputActionView& action) { OnPoint(action); });
	playerInput->RegisterAction("Playground", "Fire", self, [this](const InputActionView& action) { OnFire(action); });
	playerInput->RegisterAction("Playground", "FireAimed", self, [this](const InputActionView& action) { OnFireAimed(action); });
	playerInput->RegisterAction("Playground", "Pulse", self, [this](const InputActionView& action) { OnPulse(action); });
	playerInput->RegisterAction("Playground", "Boost", self, [this](const InputActionView& action) { OnBoost(action); });
	playerInput->RegisterAction("Playground", "Grip", self, [this](const InputActionView& action) { OnGrip(action); });
	playerInput->EnableActionMap("Default");
	playerInput->EnableActionMap("Playground");
}

void PlaygroundComponent::OnMove(const InputActionView& action)
{
	// Input has y pointing up, the world has it pointing down
	auto value = action.IsCancelled() ? Vector2F::Zero : action.ReadValue<Vector2F>();

	moveInput = Vector2F(value.x, -value.y);
}

void PlaygroundComponent::OnLook(const InputActionView& action)
{
	auto value = action.IsCancelled() ? Vector2F::Zero : action.ReadValue<Vector2F>();

	lookInput = Vector2F(value.x, -value.y);
}

void PlaygroundComponent::OnPulse(const InputActionView& action)
{
	if (action.IsStarted())
	{
		pulseRequested = true;
	}
}

void PlaygroundComponent::OnPoint(const InputActionView& action)
{
	// Window pixels with the origin top left, which is what the world is measured against once centred
	pointerInput = action.ReadValue<Vector2F>();
}

void PlaygroundComponent::OnFire(const InputActionView& action)
{
	if (action.IsStarted())
	{
		isFireDown = true;
		wasFirePressed = true;
	}
	else if (action.IsCancelled())
	{
		isFireDown = false;
	}
}

void PlaygroundComponent::OnFireAimed(const InputActionView& action)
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

void PlaygroundComponent::OnBoost(const InputActionView& action)
{
	boostInput = action.IsCancelled() ? 0.0f : action.ReadValue<float>();
}

void PlaygroundComponent::OnGrip(const InputActionView& action)
{
	gripInput = action.IsCancelled() ? 0.0f : action.ReadValue<float>();
}

void PlaygroundComponent::Drive(float deltaTime)
{
	// Already limited to length 1 and cleared of stick drift by the action's processors
	auto direction = moveInput;
	auto strength = direction.Magnitude();

	if (strength > 0.0f)
	{
		auto heading = direction * (1.0f / strength);

		velocity += heading * (ACCELERATION * strength * (1.0f + (BOOST - 1.0f) * boostInput) * deltaTime);

		if (discoveries != nullptr)
		{
			discoveries->Report(Discovery::MOVE);

			if (boostInput > 0.2f)
			{
				discoveries->Report(Discovery::BOOST);
			}
		}
	}

	velocity *= std::max(0.0f, 1.0f - DRAG * deltaTime);
	position += velocity * deltaTime;

	// Bounce off the edges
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

	if (orbTrail != nullptr)
	{
		orbTrail->GetGameObject()->GetTransform()->SetWorldPosition(position);
	}

	SetEmitting(orbTrail, velocity.Magnitude() > 60.0f);
}

void PlaygroundComponent::Aim(float deltaTime)
{
	auto pointer = pointerInput - screenCenter;
	auto isInside = pointer.x > bounds.min.x && pointer.x < bounds.max.x
		&& pointer.y > bounds.min.y && pointer.y < bounds.max.y;

	auto isGripping = gripInput > GRIP_THRESHOLD;

	// A press counts once, however many frames the button stays down
	auto isFirePressed = wasFirePressed;

	wasFirePressed = false;

	// --- Grab the orb: with the left button on it, or by squeezing the left trigger ---
	if (sling == Sling::NONE)
	{
		if (isFirePressed && isInside && (pointer - position).Magnitude() < GRAB_RADIUS)
			sling = Sling::MOUSE;
		else if (isGripping)
			sling = Sling::PAD;
	}

	// Where the orb is being pulled to: the pointer, or as far out as the right stick is pushed
	auto pull = sling == Sling::PAD ? position + lookInput * PAD_PULL_RANGE : pointer;

	// --- Let go: the orb flies the opposite way, as far as it was pulled ---
	auto isHolding = sling == Sling::MOUSE ? isFireDown : isGripping;

	if (sling != Sling::NONE && !isHolding)
	{
		velocity = (position - pull) * SLING_STRENGTH;

		if (discoveries != nullptr && velocity.Magnitude() > 200.0f)
			discoveries->Report(Discovery::SLING);

		sling = Sling::NONE;
	}

	// --- Otherwise aim, and shoot when asked: towards the pointer while the mouse button is down, or
	// along the right stick while RB is down. The stick only aims; it never shoots by itself ---
	auto aim = Vector2F::Zero;
	auto isFiring = false;

	if (sling == Sling::NONE)
	{
		if (isInside && isFireDown)
		{
			aim = pointer - position;
			isFiring = true;
		}
		else if (lookInput.Magnitude() > FIRE_DEADZONE)
		{
			aim = lookInput;
			isFiring = isAimedFireDown;
		}
	}

	shotCooldown = std::max(0.0f, shotCooldown - deltaTime);

	auto isAiming = aim.Magnitude() > 0.0f;

	if (isAiming)
	{
		aim = aim * (1.0f / aim.Magnitude());

		if (isFiring && shotCooldown <= 0.0f)
			Fire(aim);
	}

	Place(aimDot, position + aim * (ORB_SIZE * 0.5f + 12.0f), isAiming ? 1.0f : 0.0f);
	Place(reticle, pointer, isInside ? (isFireDown ? 0.75f : 1.0f) : 0.0f);

	for (size_t i = 0; i < slingDots.size(); ++i)
	{
		auto along = static_cast<float>(i + 1) / static_cast<float>(slingDots.size());

		Place(slingDots[i], position + (pull - position) * along, sling != Sling::NONE ? 1.3f - along * 0.7f : 0.0f);
	}
}

void PlaygroundComponent::Fire(const Vector2F& direction)
{
	auto shot = std::find_if(shots.begin(), shots.end(), [](const Shot& candidate) { return !candidate.isFlying; });

	if (shot == shots.end())
		return;

	shot->isFlying = true;
	shot->position = position + direction * (ORB_SIZE * 0.5f);
	shot->velocity = direction * SHOT_SPEED;
	shotCooldown = SHOT_INTERVAL;

	if (discoveries != nullptr)
	{
		discoveries->Report(Discovery::SHOOT);
	}
}

void PlaygroundComponent::Pulse()
{
	pulseTime = PULSE_SECONDS;

	BurstAt(pulseBurst, position, 90);

	for (auto& target : targets)
	{
		if (target.respawnTime > 0.0f || (target.position - position).Magnitude() >= PULSE_RADIUS)
			continue;

		Pop(target);
	}

	if (discoveries != nullptr)
	{
		discoveries->Report(Discovery::PULSE);
	}
}

void PlaygroundComponent::UpdateShots(float deltaTime)
{
	for (auto& shot : shots)
	{
		if (!shot.isFlying)
			continue;

		shot.position += shot.velocity * deltaTime;

		shot.isFlying = shot.position.x > bounds.min.x && shot.position.x < bounds.max.x
			&& shot.position.y > bounds.min.y && shot.position.y < bounds.max.y;

		for (auto& target : targets)
		{
			if (shot.isFlying && target.respawnTime <= 0.0f
				&& (target.position - shot.position).Magnitude() < (TARGET_SIZE + SHOT_SIZE) * 0.5f)
			{
				shot.isFlying = false;
				Pop(target);
			}
		}

		Place(shot.object, shot.position, shot.isFlying ? 1.0f : 0.0f);
	}
}

void PlaygroundComponent::UpdateTargets(float deltaTime)
{
	for (auto& target : targets)
	{
		if (target.respawnTime > 0.0f)
		{
			target.respawnTime -= deltaTime;

			if (target.respawnTime <= 0.0f)
			{
				target.position = RandomPoint();
				Place(target.object, target.position);
			}
		}
		else if ((target.position - position).Magnitude() < (TARGET_SIZE + ORB_SIZE) * 0.5f)
		{
			Pop(target);
		}
	}
}

void PlaygroundComponent::Pop(Target& target)
{
	target.respawnTime = TARGET_RESPAWN_SECONDS;

	Place(target.object, target.position, 0.0f);
	BurstAt(targetBurst, target.position, 40);
}

Vector2F PlaygroundComponent::RandomPoint()
{
	constexpr float MARGIN = 60.0f;

	std::uniform_real_distribution<float> x(bounds.min.x + MARGIN, bounds.max.x - MARGIN);
	std::uniform_real_distribution<float> y(bounds.min.y + MARGIN, bounds.max.y - MARGIN);

	auto point = Vector2F(x(random), y(random));

	// Not on top of the orb, or it would pop the moment it appeared
	for (auto attempt = 0; attempt < 8 && (point - position).Magnitude() < PULSE_RADIUS * 0.7f; ++attempt)
	{
		point = Vector2F(x(random), y(random));
	}

	return point;
}

void PlaygroundComponent::Update(float deltaTime)
{
	Drive(deltaTime);
	Aim(deltaTime);

	if (pulseRequested)
	{
		pulseRequested = false;
		Pulse();
	}

	UpdateShots(deltaTime);
	UpdateTargets(deltaTime);

	pulseTime = std::max(0.0f, pulseTime - deltaTime);

	// The ring grows from the orb to the pulse's reach, then goes
	Place(pulseRing, position, pulseTime > 0.0f ? 1.0f - 0.85f * (pulseTime / PULSE_SECONDS) : 0.0f);
	Place(orb, position);
}