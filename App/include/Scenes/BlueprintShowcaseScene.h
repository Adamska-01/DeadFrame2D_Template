#pragma once
#include "Blueprints/ExampleBlueprint.h"
#include <Core/Math/Vector2.h>
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <Engine/ECS/Entity/Object/Handle/ObjectHandle.h>
#include <Engine/ECS/System/Scene/Scene.h>
#include <string>
#include <vector>


/**
 * @brief Showcases reusable GameObject blueprints composed of multiple components.
 *
 * ExampleBlueprint provides the objects shown in the scene, while SliderBlueprint provides controls
 * that modify their properties at runtime.
 */
class BlueprintShowcaseScene : public DF2D::Engine::Scene
{
private:
	/** @brief Maximum number of blueprint instances that can be shown at once. */
	static constexpr size_t MAX_INSTANCES = 5;


	std::vector<DF2D::Engine::ObjectHandle<ExampleBlueprint>> instances;

	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> controlPanel;

	float spinSpeed = 0.0f;

	bool spinReversed = false;


	/** @brief Creates the blueprint instances used by the scene. */
	void CreateInstances();

	/** @brief Creates a labelled control row. */
	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> CreateRow(const std::string& label);

	/** @brief Creates a slider row and applies its value through the provided callback. */
	template <typename ApplyFn>
	void CreateSliderRow(
		const std::string& label,
		float minValue,
		float maxValue,
		float initialValue,
		const std::string& suffix,
		ApplyFn&& apply);

	/** @brief Shows the requested number of instances and hides the rest. */
	void ApplyInstanceCount(int count);

	/** @brief Applies the current spin settings to every instance. */
	void ApplySpin();

	/** @brief Applies an operation to every live instance. */
	template <typename ApplyFn>
	void ForEachInstance(ApplyFn&& apply);


public:
	BlueprintShowcaseScene() = default;

	virtual ~BlueprintShowcaseScene() override = default;


	virtual void Enter() override;
};