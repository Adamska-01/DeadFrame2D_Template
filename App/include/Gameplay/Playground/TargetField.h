#pragma once
#include "Data/Input/PlaygroundBounds.h"
#include "Data/Input/Target.h"
#include <array>
#include <Core/Math/Vector2.h>
#include <Engine/ECS/Component/Particles/ParticleEmitter.h>
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>
#include <random>


/** @brief The targets scattered over the playground. A popped one comes back somewhere else. */
class TargetField
{
private:
	static constexpr size_t COUNT = 6;


	std::array<Target, COUNT> targets;

	PlaygroundBounds bounds;

	DF2D::Engine::ComponentHandle<DF2D::Engine::ParticleEmitter> burst;

	/** @brief Fixed seed, so targets appear in the same places each visit. */
	std::minstd_rand random;


	DF2D::Core::Vector2F RandomPoint(const DF2D::Core::Vector2F& keepClearOf);

	void Pop(Target& target);


public:
	explicit TargetField(const PlaygroundBounds& bounds);


	void Build(const DF2D::Core::Vector2F& keepClearOf);

	/** @brief Brings back popped targets and pops any the orb touches. */
	void Update(float deltaTime, const DF2D::Core::Vector2F& orbPosition);

	/** @return True if a target near the point was popped. */
	bool PopAt(const DF2D::Core::Vector2F& point, float radius);

	/** @brief Pops every target within `radius` of the point. */
	void PopAll(const DF2D::Core::Vector2F& point, float radius);
};