#pragma once
#include <Core/Math/Color.h>
#include <Core/Math/Vector2.h>
#include <Engine/ECS/Component/Particles/ParticleEmitter.h>
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <Engine/ECS/Entity/Object/Handle/ObjectHandle.h>
#include <string>


/** @brief Sprites and effects for the playground. */
namespace PlaygroundVisuals
{
	/** @brief A soft disc, or a ring if a thickness is given. */
	std::string CreateDiscTexture(int size, const DF2D::Core::Color& color, float thickness = 0.0f);

	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> CreateSprite(const std::string& texture, int size, int sortOffset);

	/** @brief A particle trail. With no emission rate it only bursts. */
	DF2D::Engine::ComponentHandle<DF2D::Engine::ParticleEmitter> CreateEmitter(
		const DF2D::Core::Color& color,
		float rate,
		float speed,
		float size,
		float lifetime);

	void BurstAt(
		const DF2D::Engine::ComponentHandle<DF2D::Engine::ParticleEmitter>& emitter,
		const DF2D::Core::Vector2F& position,
		int count);

	void SetEmitting(const DF2D::Engine::ComponentHandle<DF2D::Engine::ParticleEmitter>& emitter, bool isEmitting);

	/** @brief Moves and scales a sprite. Scale zero hides it. */
	void Place(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& object,
		const DF2D::Core::Vector2F& position,
		float scale = 1.0f);
}