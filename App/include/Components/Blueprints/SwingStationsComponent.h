#pragma once
#include "Blueprints/SwingStationBlueprint.h"
#include "Data/Blueprints/SheetLayout.h"
#include <Engine/ECS/Component/UI/Text.h>
#include <Engine/ECS/Entity/Component/Core/GameComponent.h>
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>
#include <Engine/ECS/Entity/Object/Handle/ObjectHandle.h>
#include <vector>


/** @brief Applies the sidebar controls to every station. */
class SwingStationsComponent : public DF2D::Engine::GameComponent
{
	TYPE_INFO(SwingStationsComponent, DF2D::Engine::GameComponent);


private:
	SheetLayout sheet;

	std::vector<DF2D::Engine::ObjectHandle<SwingStationBlueprint>> stations;

	DF2D::Engine::ComponentHandle<DF2D::Engine::Text> countText;

	DF2D::Engine::ComponentHandle<DF2D::Engine::Text> transformText;

	DF2D::Engine::ComponentHandle<DF2D::Engine::Text> motionText;

	int instanceCount = 0;

	float spinSpeed = 0.0f;

	bool isSpinReversed = false;


	template <typename ApplyFn>
	void ForEachInstance(ApplyFn&& apply);

	void ApplySpin();

	/** @brief World X of a station, keeping the shown ones centred. */
	float StationX(size_t index) const;

	void RefreshReadouts();


public:
	SwingStationsComponent(
		const SheetLayout& sheet,
		const std::vector<DF2D::Engine::ObjectHandle<SwingStationBlueprint>>& stations);


	/** @brief Texts updated by the controls. Any of them may be empty. */
	void SetReadouts(
		const DF2D::Engine::ComponentHandle<DF2D::Engine::Text>& count,
		const DF2D::Engine::ComponentHandle<DF2D::Engine::Text>& transform,
		const DF2D::Engine::ComponentHandle<DF2D::Engine::Text>& motion);

	/** @brief Shows this many instances, centred, and hides the rest. */
	void SetInstanceCount(int count);

	void SetScale(float scale);

	void SetSpinSpeed(float degreesPerSecond);

	void SetSpinReversed(bool isReversed);

	void SetSwing(float amplitude);
};