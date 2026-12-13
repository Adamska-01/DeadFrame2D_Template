#pragma once
#include <Data/Systems/Input/InputControlState.h>
#include <Engine/ECS/Entity/Component/Core/GameComponent.h>


namespace DF2D::Core
{
	class IInputDeviceProvider;
}


/** @brief For the device drawings only. Game code should use input actions. */
namespace DeviceUtils
{
	/** @brief Also true on the release frame, so a quick tap still shows. */
	bool IsDown(const DF2D::Data::InputControlState& state);

	/** @brief Call once in Init and keep the result. */
	DF2D::Core::IInputDeviceProvider& GetDevices(const DF2D::Engine::GameComponent& component);
}