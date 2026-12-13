#include "Components/Input/HoldToExitComponent.h"
#include "Scenes/ExampleScene.h"
#include "Utilities/Input/DeviceUtils.h"
#include <algorithm>
#include <Core/Context/Systems/Input/Devices/Abstractions/IInputDeviceProvider.h>
#include <Core/Context/Systems/Input/Devices/DeviceTypes/ControllerInputDevice.h>
#include <Core/Context/Systems/Input/Devices/DeviceTypes/KeyboardInputDevice.h>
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
	devices = &DeviceUtils::GetDevices(*this);
}

void HoldToExitComponent::Update(float deltaTime)
{
	// Set here because the button overwrites it while being created
	if (!hasLeftFocusOrder && backButton != nullptr)
	{
		backButton->SetStyleProperty(UIStyleProperty::TAB_INDEX, "none");
		hasLeftFocusOrder = true;
	}

	auto escape = devices->Keyboard()->GetButtonState(KeyboardKeyCode::ESCAPE);
	auto* controller = devices->CurrentController();

	auto isHolding = escape.pressed || escape.held
		|| (controller != nullptr && controller->GetButtonState(ControllerButtonCode::B).held);

	auto previousTime = heldTime;
	heldTime = isHolding ? heldTime + deltaTime : 0.0f;

	if (heldTime != previousTime && fill != nullptr)
	{
		fill->SetSizeDelta({ fillWidth * std::min(heldTime / HOLD_SECONDS, 1.0f), fill->GetSizeDelta().y });
	}

	if (heldTime >= HOLD_SECONDS && previousTime < HOLD_SECONDS)
	{
		SceneManager::LoadScene<ExampleScene>();
	}
}