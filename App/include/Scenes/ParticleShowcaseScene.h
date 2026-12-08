#pragma once
#include <array>
#include <Core/Math/Vector2.h>
#include <Data/Components/Particles/ParticleEmitterProperties.h>
#include <Engine/Blueprints/UI/SliderBlueprint.h>
#include <Engine/ECS/Component/Particles/ParticleEmitter.h>
#include <Engine/ECS/Component/UI/RectTransform.h>
#include <Engine/ECS/Component/UI/Text.h>
#include <Engine/ECS/Component/UI/Toggle.h>
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <Engine/ECS/Entity/Object/Handle/ObjectHandle.h>
#include <Engine/ECS/System/Scene/Scene.h>
#include <string>
#include <vector>


/**
 * @brief Showcases the built-in particle presets.
 *
 * A full-width stage holds one emitter per preset, each with a card underneath showing what it is
 * doing right now. A dock along the bottom scales all of them at once.
 */
class ParticleShowcaseScene : public DF2D::Engine::Scene
{
private:
	static constexpr size_t PRESET_COUNT = 5;


	/** @brief One preset on the stage: its emitter, the values it started with and its read-outs. */
	struct Lane
	{
		DF2D::Engine::ComponentHandle<DF2D::Engine::ParticleEmitter> emitter;

		/** @brief The preset as authored, which the sliders scale from. */
		DF2D::Data::ParticleEmitterProperties base;

		DF2D::Engine::ComponentHandle<DF2D::Engine::Text> countText;

		DF2D::Engine::ComponentHandle<DF2D::Engine::RectTransform> meterFill;

		/** @brief Label of the card's button, which reads Pause or Resume for a continuous emitter. */
		DF2D::Engine::ComponentHandle<DF2D::Engine::Text> actionText;

		bool isPaused = false;

		int shownCount = -1;
	};


	/** @brief The scales the dock's sliders control, where 1 is the preset as authored. */
	struct Modifiers
	{
		float emission = 1.0f;

		float size = 1.0f;

		float speed = 1.0f;

		float gravity = 1.0f;
	};


	std::array<Lane, PRESET_COUNT> lanes;

	Modifiers modifiers;

	std::vector<DF2D::Engine::ComponentHandle<DF2D::Engine::Slider>> sliders;

	DF2D::Engine::ComponentHandle<DF2D::Engine::Toggle> autoBurstToggle;

	DF2D::Engine::ComponentHandle<DF2D::Engine::Text> totalText;

	/** @brief Canvas units to render-target pixels. */
	float uiScale = 1.0f;

	DF2D::Core::Vector2F canvasSize;

	float autoBurstTimer = 0.0f;

	int shownTotal = -1;


	/** @brief Places the emitters and draws the stage they stand on. */
	void CreateStage(const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& canvasObject);

	/** @brief Builds the card under one lane. */
	void CreateLaneCard(const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& canvasObject, size_t index, const std::string& name);

	/** @brief Builds the dock: sliders, auto burst and the scene's actions. */
	void CreateDock(const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& canvasObject);

	/** @brief Adds a labelled percentage slider that writes into `modifiers`. */
	void CreateModifierSlider(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& dock,
		const std::string& label,
		const DF2D::Core::Vector2F& position,
		float sliderWidth,
		float minPercent,
		float maxPercent,
		float Modifiers::* target);

	/** @brief Writes the scaled preset values to every emitter. */
	void ApplyModifiers();

	/** @brief Pauses or resumes a continuous emitter, or fires a one-shot one again. */
	void RunLaneAction(size_t index);

	/** @brief Puts the sliders, auto burst and every paused emitter back to how the scene opened. */
	void ResetControls();

	/** @brief Re-fires the configured burst on every emitter at once. */
	void BurstAll();


public:
	ParticleShowcaseScene() = default;

	virtual ~ParticleShowcaseScene() override = default;


	virtual void Enter() override;

	virtual void Update(float deltaTime) override;
};