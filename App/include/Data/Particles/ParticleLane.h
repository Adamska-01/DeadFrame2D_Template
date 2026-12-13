#pragma once
#include <Data/Components/Particles/ParticleEmitterProperties.h>
#include <Engine/ECS/Component/Particles/ParticleEmitter.h>
#include <Engine/ECS/Component/UI/RectTransform.h>
#include <Engine/ECS/Component/UI/Text.h>
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>


/** @brief One emitter on the stage and its card. */
struct ParticleLane
{
	DF2D::Engine::ComponentHandle<DF2D::Engine::ParticleEmitter> emitter;

	/** @brief The original preset values. Sliders scale from these. */
	DF2D::Data::ParticleEmitterProperties base;

	DF2D::Engine::ComponentHandle<DF2D::Engine::Text> countText;

	DF2D::Engine::ComponentHandle<DF2D::Engine::RectTransform> meterFill;

	/** @brief Text of the card's button, such as Pause or Resume. */
	DF2D::Engine::ComponentHandle<DF2D::Engine::Text> actionText;

	bool isPaused = false;

	int shownCount = -1;
};