#pragma once
// Must come before Scene.h, or Scene is left incomplete
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <Engine/ECS/System/Scene/Scene.h>


/**
 * @brief Shows the built-in particle presets.
 *
 * One emitter per preset with a card of live numbers, and a bar that scales them all.
 */
class ParticleShowcaseScene : public DF2D::Engine::Scene
{
public:
	ParticleShowcaseScene() = default;

	virtual ~ParticleShowcaseScene() override = default;


	virtual void Enter() override;
};