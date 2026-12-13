#include "Components/Input/ControllerViewComponent.h"
#include <cmath>
#include <Core/Context/Systems/Input/Devices/Abstractions/IInputDeviceProvider.h>
#include <Core/Context/Systems/Input/Devices/DeviceTypes/ControllerInputDevice.h>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using Button = DF2D::Models::ControllerButtonCode;
using Axis = DF2D::Models::ControllerAxisCode;


namespace
{
	constexpr float PAD_WIDTH = 420.0f;
	constexpr float TRIGGER_WIDTH = 96.0f;
	constexpr float STICK_SIZE = 82.0f;
	constexpr float KNOB_SIZE = 44.0f;
	constexpr float FACE_SIZE = 34.0f;
}


void ControllerViewComponent::Build(float width, float top)
{
	auto self = GetGameObject();
	auto left = (width - PAD_WIDTH) * 0.5f;
	auto at = [left, top](float x, float y) { return Vector2F(left + x, top + y); };

	InputView::CreateBox(self, at(0.0f, 56.0f), { PAD_WIDTH, 210.0f }, "pad-body");

	auto addButton = [&](Button code, const Vector2F& position, const Vector2F& size, const char* className, const char* label)
	{
		auto box = InputView::CreateBox(self, position, size, className);

		if (label != nullptr)
		{
			InputView::CreateLabel(box->GetGameObject(), label, { 0.0f, size.y * 0.5f - 10.0f }, { size.x - 2.0f, 18.0f }, 14.0f);
		}

		buttons.emplace_back(code, InputView::Lamp{ box });
	};

	// Triggers fill from the left as they are squeezed
	for (auto i = 0; i < 2; ++i)
	{
		auto x = i == 0 ? 36.0f : PAD_WIDTH - 36.0f - TRIGGER_WIDTH;

		InputView::CreateBox(self, at(x, 0.0f), { TRIGGER_WIDTH, 16.0f }, "trigger-well");

		triggers[i].axis = i == 0 ? Axis::LEFT_TRIGGER : Axis::RIGHT_TRIGGER;
		triggers[i].fill = InputView::CreateBox(self, at(x, 0.0f), { 0.0f, 16.0f }, "trigger-fill");

		InputView::CreateLabel(self, i == 0 ? "LT" : "RT", at(x + (i == 0 ? -34.0f : TRIGGER_WIDTH + 6.0f), -1.0f),
			{ 28.0f, 18.0f }, 14.0f, InputView::DIM_COLOR);
	}

	addButton(Button::LEFT_SHOULDER, at(36.0f, 24.0f), { TRIGGER_WIDTH, 24.0f }, "pad-button", "LB");
	addButton(Button::RIGHT_SHOULDER, at(PAD_WIDTH - 36.0f - TRIGGER_WIDTH, 24.0f), { TRIGGER_WIDTH, 24.0f }, "pad-button", "RB");

	auto addStick = [&](int index, Axis horizontal, Axis vertical, Button click, float x, float y)
	{
		InputView::CreateBox(self, at(x, y), { STICK_SIZE, STICK_SIZE }, "well");

		auto rest = at(x + (STICK_SIZE - KNOB_SIZE) * 0.5f, y + (STICK_SIZE - KNOB_SIZE) * 0.5f);

		sticks[index] = Stick
		{
			.horizontal = horizontal,
			.vertical = vertical,
			.knob = InputView::Lamp{ InputView::CreateBox(self, rest, { KNOB_SIZE, KNOB_SIZE }, "stick") },
			.click = click,
			.rest = rest,
			.shown = rest
		};
	};

	addStick(0, Axis::LEFT_STICK_X, Axis::LEFT_STICK_Y, Button::LEFT_STICK, 34.0f, 78.0f);
	addStick(1, Axis::RIGHT_STICK_X, Axis::RIGHT_STICK_Y, Button::RIGHT_STICK, 238.0f, 164.0f);

	// D-pad
	addButton(Button::DPAD_UP, at(127.0f, 166.0f), { 28.0f, 30.0f }, "pad-button", nullptr);
	addButton(Button::DPAD_DOWN, at(127.0f, 222.0f), { 28.0f, 30.0f }, "pad-button", nullptr);
	addButton(Button::DPAD_LEFT, at(99.0f, 195.0f), { 30.0f, 28.0f }, "pad-button", nullptr);
	addButton(Button::DPAD_RIGHT, at(153.0f, 195.0f), { 30.0f, 28.0f }, "pad-button", nullptr);

	// Face buttons, in a diamond
	addButton(Button::Y, at(330.0f, 76.0f), { FACE_SIZE, FACE_SIZE }, "pad-face", "Y");
	addButton(Button::X, at(296.0f, 108.0f), { FACE_SIZE, FACE_SIZE }, "pad-face", "X");
	addButton(Button::B, at(364.0f, 108.0f), { FACE_SIZE, FACE_SIZE }, "pad-face", "B");
	addButton(Button::A, at(330.0f, 140.0f), { FACE_SIZE, FACE_SIZE }, "pad-face", "A");

	addButton(Button::BACK, at(150.0f, 108.0f), { 36.0f, 18.0f }, "pad-button", nullptr);
	addButton(Button::GUIDE, at(196.0f, 76.0f), { 28.0f, 28.0f }, "pad-face", nullptr);
	addButton(Button::START, at(234.0f, 108.0f), { 36.0f, 18.0f }, "pad-button", nullptr);

	status = InputView::CreateLabel(self, "", { 8.0f, top + 280.0f }, { width - 16.0f, 20.0f }, 14.0f, InputView::DIM_COLOR);
}

void ControllerViewComponent::Init()
{
	devices = &InputView::GetDevices(*this);
}

void ControllerViewComponent::Update(float deltaTime)
{
	// Null when nothing is plugged in, in which case everything below reads as at rest
	auto* controller = devices->CurrentController();

	for (auto& [code, lamp] : buttons)
	{
		lamp.Set(controller != nullptr && InputView::IsDown(controller->GetButtonState(code)));
	}

	for (auto& stick : sticks)
	{
		auto offset = Vector2F::Zero;

		if (controller != nullptr)
		{
			offset = Vector2F(
				controller->GetAxisState(stick.horizontal).value,
				controller->GetAxisState(stick.vertical).value);
		}

		stick.knob.Set(controller != nullptr && InputView::IsDown(controller->GetButtonState(stick.click)));

		auto position = stick.rest + offset * ((STICK_SIZE - KNOB_SIZE) * 0.5f);

		if ((position - stick.shown).Magnitude() > 0.25f && stick.knob.box != nullptr)
		{
			stick.shown = position;
			stick.knob.box->SetAnchoredPosition(position);
		}
	}

	for (auto& trigger : triggers)
	{
		auto value = controller != nullptr ? controller->GetAxisState(trigger.axis).value : 0.0f;

		if (std::abs(value - trigger.shown) > 0.005f && trigger.fill != nullptr)
		{
			trigger.shown = value;
			trigger.fill->SetSizeDelta({ TRIGGER_WIDTH * value, 16.0f });
		}
	}

	auto message = controller != nullptr
		? "Connected: " + controller->Name()
		: std::string("No controller - plug one in any time");

	if (message != shownStatus && status != nullptr)
	{
		shownStatus = message;
		status->SetText(message);
	}
}