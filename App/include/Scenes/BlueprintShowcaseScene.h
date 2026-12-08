#pragma once
#include "Blueprints/SwingStationBlueprint.h"
#include <Core/Math/Vector2.h>
#include <Engine/ECS/Component/UI/Text.h>
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <Engine/ECS/Entity/Object/Handle/ObjectHandle.h>
#include <Engine/ECS/System/Scene/Scene.h>
#include <string>
#include <vector>


/**
 * @brief Showcases reusable GameObject blueprints composed of multiple components.
 *
 * Laid out as a drafting table: a sheet on the left where ExampleBlueprint instances stand, each on a
 * rail marking how far it swings, and a sidebar with the controls and a live breakdown of what one
 * instance is made of. SliderBlueprint and ButtonBlueprint provide the controls themselves.
 */
class BlueprintShowcaseScene : public DF2D::Engine::Scene
{
private:
	/** @brief Maximum number of blueprint instances that can be shown at once. */
	static constexpr size_t MAX_INSTANCES = 5;


	std::vector<DF2D::Engine::ObjectHandle<SwingStationBlueprint>> stations;

	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> sidebar;

	DF2D::Engine::ComponentHandle<DF2D::Engine::Text> countText;

	DF2D::Engine::ComponentHandle<DF2D::Engine::Text> transformText;

	DF2D::Engine::ComponentHandle<DF2D::Engine::Text> motionText;

	/** @brief The sheet's centre in world space. */
	DF2D::Core::Vector2F sheetCenter;

	/** @brief The sheet's top-left corner on screen, in render-target pixels. */
	DF2D::Core::Vector2F sheetTopLeft;

	DF2D::Core::Vector2I sheetSize;

	/** @brief Canvas units to render-target pixels. */
	float uiScale = 1.0f;

	/** @brief Distance between neighbouring instances, narrowed when the sheet is small. */
	float instanceSpacing = 0.0f;

	int instanceCount = 0;

	float spinSpeed = 0.0f;

	bool spinReversed = false;


	/** @brief Works out where the sheet goes from the render target and the sidebar's width. */
	void LayOutSheet(const DF2D::Core::Vector2I& referenceResolution);

	/** @brief Draws the gridded sheet the instances stand on. */
	void CreateSheet();

	/** @brief Writes the sheet's heading, instance count and footnote. */
	void CreateSheetCaptions(const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& canvasObject);

	/** @brief Creates one station for every instance the scene can show. */
	void CreateStations(const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& canvasObject);

	/** @brief Builds the sidebar: header, controls, composition and the Back button. */
	void CreateSidebar(const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& canvasObject, float height);

	/** @brief Starts a new group in the sidebar: a gap, then a ruled heading. */
	void CreateSection(const std::string& heading);

	/** @brief Adds one component of the blueprint to the composition list and returns its value text. */
	DF2D::Engine::ComponentHandle<DF2D::Engine::Text> CreateComponentEntry(const std::string& name, const std::string& value);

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

	/** @brief Rewrites the figures that follow the controls. */
	void RefreshReadouts();

	/** @brief World X of the station at `index` when `instanceCount` are on the sheet. */
	float StationX(size_t index) const;

	/** @brief Applies an operation to every live instance. */
	template <typename ApplyFn>
	void ForEachInstance(ApplyFn&& apply);


public:
	BlueprintShowcaseScene() = default;

	virtual ~BlueprintShowcaseScene() override = default;


	virtual void Enter() override;
};
