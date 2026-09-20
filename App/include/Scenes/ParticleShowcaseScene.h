#pragma once
#include <Core/Math/Vector2.h>
#include <Data/Components/UI/Layout/UIAnchor.h>
#include <Engine/ECS/Component/Particles/ParticleEmitter.h>
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <Engine/ECS/System/Scene/Scene.h>
#include <string>
#include <vector>


class ParticleShowcaseScene : public DF2D::Engine::Scene
{
private:
	std::vector<DF2D::Engine::ComponentHandle<DF2D::Engine::ParticleEmitter>> emitters;


	/** @brief Re-fires the configured burst on every emitter at once. */
	void BurstAll();


public:
	ParticleShowcaseScene() = default;

	virtual ~ParticleShowcaseScene() override = default;


	virtual void Enter() override;
};