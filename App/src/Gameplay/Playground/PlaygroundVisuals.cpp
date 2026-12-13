#include "Constants/Paths/AppPaths.h"
#include "Gameplay/Playground/PlaygroundVisuals.h"
#include "Utilities/Rendering/PixelImage.h"
#include "Utilities/Scene/SceneSetup.h"
#include <Data/Components/Particles/ParticleEmitterProperties.h>
#include <Engine/ECS/Component/Transform.h>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Data;


namespace PlaygroundVisuals
{
	std::string CreateDiscTexture(int size, const Color& color, float thickness)
	{
		PixelImage image({ size, size });
		image.DrawDisc(color, thickness);

		return image.Register();
	}

	ObjectHandle<GameObject> CreateSprite(const std::string& texture, int size, int sortOffset)
	{
		auto object = GameObject::Instantiate<GameObject>();

		SceneSetup::AddSprite(object, texture, { size, size }, sortOffset);

		return object;
	}

	ComponentHandle<ParticleEmitter> CreateEmitter(const Color& color, float rate, float speed, float size, float lifetime)
	{
		auto fade = color;
		fade.a = 0;

		auto properties = ParticleEmitterProperties
		{
			.texturePath = Constants::Paths::Files::PARTICLE_DOT,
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

	void SetEmitting(const ComponentHandle<ParticleEmitter>& emitter, bool isEmitting)
	{
		if (emitter == nullptr || emitter->IsPlaying() == isEmitting)
			return;

		if (isEmitting)
		{
			emitter->Play();
		}
		else
		{
			emitter->Stop();
		}
	}

	void Place(const ObjectHandle<GameObject>& object, const Vector2F& position, float scale)
	{
		if (object == nullptr)
			return;

		object->GetTransform()->SetWorldPosition(position);
		object->GetTransform()->SetLocalScale({ scale, scale });
	}
}