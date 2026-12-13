#include "Utilities/Input/DeviceUtils.h"
#include <Core/Context/Systems/Input/Devices/Abstractions/IInputDeviceProvider.h>
#include <Core/Context/Systems/Input/Input.h>
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <Utilities/Debugging/Guards.h>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Data;
using namespace DF2D::Utilities;


namespace DeviceUtils
{
	bool IsDown(const InputControlState& state)
	{
		return state.pressed || state.held || state.released;
	}

	IInputDeviceProvider& GetDevices(const GameComponent& component)
	{
		auto* input = Guard::AgainstNullAssignment(component.GetGameObject()->CoreContext().input, NAME_OF(input));

		return *input->Devices();
	}
}