#pragma once
#include "Data/Input/StickView.h"
#include "Data/Input/TriggerView.h"
#include "Utilities/UI/Lamp.h"
#include <array>
#include <Core/Math/Vector2.h>
#include <Engine/ECS/Component/UI/Text.h>
#include <Engine/ECS/Entity/Component/Core/GameComponent.h>
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>
#include <Models/Input/Controls/ControllerButtonCode.h>
#include <string>
#include <utility>
#include <vector>


namespace DF2D::Core
{
	class ControllerInputDevice;

	class IInputDeviceProvider;
}


/** @brief A drawing of a gamepad that follows the connected controller. */
class ControllerViewComponent : public DF2D::Engine::GameComponent
{
	TYPE_INFO(ControllerViewComponent, DF2D::Engine::GameComponent);


private:
	DF2D::Core::IInputDeviceProvider* devices = nullptr;

	std::vector<std::pair<DF2D::Models::ControllerButtonCode, Lamp>> buttons;

	std::array<StickView, 2> sticks;

	std::array<TriggerView, 2> triggers;

	DF2D::Engine::ComponentHandle<DF2D::Engine::Text> status;

	std::string shownStatus;


	/** @param origin: Top-left corner of the pad, relative to this object. */
	void BuildTriggers(const DF2D::Core::Vector2F& origin);

	void BuildSticks(const DF2D::Core::Vector2F& origin);

	void BuildButtons(const DF2D::Core::Vector2F& origin);

	// Null when no controller is plugged in. Everything then shows as released.
	void UpdateButtons(const DF2D::Core::ControllerInputDevice* controller);

	void UpdateSticks(const DF2D::Core::ControllerInputDevice* controller);

	void UpdateTriggers(const DF2D::Core::ControllerInputDevice* controller);

	void UpdateStatus(const DF2D::Core::ControllerInputDevice* controller);


public:
	virtual void Init() override;

	virtual void Update(float deltaTime) override;


	/** @brief Draws the pad, centred in `width`. */
	void Build(float width, float top);
};