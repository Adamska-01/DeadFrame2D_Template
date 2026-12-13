#include "Components/Input/HoldToExitComponent.h"
#include "Scenes/ExampleScene.h"
#include <algorithm>
#include <Core/Context/Systems/Input/Devices/Abstractions/IInputDeviceProvider.h>
#include <Core/Context/Systems/Input/Devices/DeviceTypes/ControllerInputDevice.h>
#include <Core/Context/Systems/Input/Devices/DeviceTypes/KeyboardInputDevice.h>
#include <Core/Context/Systems/Input/Input.h>
#include <Data/Systems/UI/UIStyleProperty.h>
#include <Engine/ECS/System/Scene/SceneManager.h>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Data;
using namespace DF2D::Models;


namespace
{
	constexpr float HOLD_SECONDS = 0.8f;
}


HoldToExitComponent::HoldToExitComponent(
	const ComponentHandle<Button>& backButton,
	const ComponentHandle<RectTransform>& fill,
	float fillWidth)
	: backButton(backButton),
	fill(fill),
	fillWidth(fillWidth)
{
}

void HoldToExitComponent::Init()
{
	devices = &InputView::GetDevices(*this);
}

void HoldToExitComponent::Update(float deltaTime)
{
	// Done here rather than when the button is made: the button sets this itself as its element appears
	if (!hasLeftFocusOrder && backButton != nullptr)
	{
		backButton->SetStyleProperty(UIStyleProperty::TAB_INDEX, "none");
		hasLeftFocusOrder = true;
	}

	auto escape = devices->Keyboard()->GetButtonState(KeyboardKeyCode::ESCAPE);
	auto* controller = devices->CurrentController();

	auto isHolding = escape.pressed || escape.held
		|| (controller != nullptr && controller->GetButtonState(ControllerButtonCode::B).held);

	auto previous = held;
	held = isHolding ? held + deltaTime : 0.0f;

	if (held != previous && fill != nullptr)
	{
		fill->SetSizeDelta({ fillWidth * std::min(held / HOLD_SECONDS, 1.0f), fill->GetSizeDelta().y });
	}

	if (held >= HOLD_SECONDS && previous < HOLD_SECONDS)
	{
		SceneManager::LoadScene<ExampleScene>();
	}
}