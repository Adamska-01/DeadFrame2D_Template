#pragma once
#include "Constants/UI/ParticlesLayout.h"
#include "Data/Particles/ParticleLane.h"
#include "Data/Particles/ParticleModifiers.h"
#include <array>
#include <Engine/ECS/Component/UI/Slider.h>
#include <Engine/ECS/Component/UI/Toggle.h>
#include <Engine/ECS/Entity/Component/Core/GameComponent.h>
#include <vector>


/** @brief Controls the emitters and shows their particle counts. */
class ParticleLanesComponent : public DF2D::Engine::GameComponent
{
	TYPE_INFO(ParticleLanesComponent, DF2D::Engine::GameComponent);


private:
	std::array<ParticleLane, Constants::ParticlesLayout::PRESET_COUNT> lanes;

	ParticleModifiers modifiers;

	std::vector<DF2D::Engine::ComponentHandle<DF2D::Engine::Slider>> sliders;

	DF2D::Engine::ComponentHandle<DF2D::Engine::Toggle> autoBurstToggle;

	DF2D::Engine::ComponentHandle<DF2D::Engine::Text> totalText;

	/** @brief Width of a full particle meter, in canvas units. */
	float meterWidth;

	float autoBurstTimer = 0.0f;

	int shownTotal = -1;


	/** @brief Applies the slider values to every emitter. */
	void ApplyModifiers();

	void UpdateAutoBurst(float deltaTime);

	void UpdateReadouts();


public:
	explicit ParticleLanesComponent(float meterWidth);


	virtual void Update(float deltaTime) override;


	ParticleLane& GetLane(size_t index);

	void SetTotalText(const DF2D::Engine::ComponentHandle<DF2D::Engine::Text>& text);

	/** @brief A slider to put back to 100% on reset. */
	void AddSlider(const DF2D::Engine::ComponentHandle<DF2D::Engine::Slider>& slider);

	void SetAutoBurstToggle(const DF2D::Engine::ComponentHandle<DF2D::Engine::Toggle>& toggle);

	void SetModifier(float ParticleModifiers::* modifier, float value);

	/** @brief Turning it on bursts right away, not after the first wait. */
	void RestartAutoBurst(bool isOn);

	/** @brief Pauses or resumes a continuous emitter, or fires a one-shot one again. */
	void RunLaneAction(size_t index);

	/** @brief Bursts every emitter at once. */
	void BurstAll();

	/** @brief Resets the sliders, resumes paused emitters and turns auto burst off. */
	void Reset();
};