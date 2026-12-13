#include "Components/Input/ControllerViewComponent.h"
#include "Constants/UI/Palette.h"
#include "Utilities/Input/DeviceUtils.h"
#include "Utilities/UI/UIFactory.h"
#include <cmath>
#include <Core/Context/Systems/Input/Devices/Abstractions/IInputDeviceProvider.h>
#include <Core/Context/Systems/Input/Devices/DeviceTypes/ControllerInputDevice.h>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace Constants::Palette;
using PadButton = DF2D::Models::ControllerButtonCode;
using Axis = DF2D::Models::ControllerAxisCode;


namespace
{
	constexpr float PAD_WIDTH = 420.0f;

	constexpr float TRIGGER_WIDTH = 96.0f;

	constexpr float TRIGGER_HEIGHT = 16.0f;

	/** @brief Distance from the pad's sides to the triggers and shoulder buttons. */
	constexpr float SHOULDER_INSET = 36.0f;

	constexpr float STICK_SIZE = 82.0f;

	constexpr float KNOB_SIZE = 44.0f;

	constexpr float STICK_TRAVEL = (STICK_SIZE - KNOB_SIZE) * 0.5f;

	constexpr float FACE_SIZE = 34.0f;
}


void ControllerViewComponent::BuildTriggers(const Vector2F& origin)
{
	auto self = GetGameObject();

	// Triggers fill left to right
	for (auto i = 0; i < 2; ++i)
	{
		auto isLeft = i == 0;
		auto x = isLeft ? SHOULDER_INSET : PAD_WIDTH - SHOULDER_INSET - TRIGGER_WIDTH;
		auto position = origin + Vector2F(x, 0.0f);
		auto labelX = x + (isLeft ? -34.0f : TRIGGER_WIDTH + 6.0f);

		UIFactory::CreateBox(self, position, { TRIGGER_WIDTH, TRIGGER_HEIGHT }, "trigger-well");

		triggers[i].axis = isLeft ? Axis::LEFT_TRIGGER : Axis::RIGHT_TRIGGER;
		triggers[i].fill = UIFactory::CreateBox(self, position, { 0.0f, TRIGGER_HEIGHT }, "trigger-fill");

		UIFactory::CreateLabel(self, isLeft ? "LT" : "RT", origin + Vector2F(labelX, -1.0f),
			{ 28.0f, 18.0f }, 14.0f, DIM_COLOR);
	}
}

void ControllerViewComponent::BuildSticks(const Vector2F& origin)
{
	auto self = GetGameObject();

	auto addStick = [&](int index, Axis horizontal, Axis vertical, PadButton click, const Vector2F& offset)
	{
		auto position = origin + offset;
		auto rest = position + Vector2F(STICK_TRAVEL, STICK_TRAVEL);

		UIFactory::CreateBox(self, position, { STICK_SIZE, STICK_SIZE }, "well");

		sticks[index] = StickView
		{
			.horizontal = horizontal,
			.vertical = vertical,
			.knob = Lamp{ UIFactory::CreateBox(self, rest, { KNOB_SIZE, KNOB_SIZE }, "stick") },
			.click = click,
			.rest = rest,
			.shown = rest
		};
	};

	addStick(0, Axis::LEFT_STICK_X, Axis::LEFT_STICK_Y, PadButton::LEFT_STICK, { 34.0f, 78.0f });
	addStick(1, Axis::RIGHT_STICK_X, Axis::RIGHT_STICK_Y, PadButton::RIGHT_STICK, { 238.0f, 164.0f });
}

void ControllerViewComponent::BuildButtons(const Vector2F& origin)
{
	auto self = GetGameObject();

	auto addButton = [&](PadButton code, const Vector2F& offset, const Vector2F& size, const char* className, const char* label)
	{
		auto box = UIFactory::CreateBox(self, origin + offset, size, className);

		if (label != nullptr)
		{
			UIFactory::CreateLabel(box->GetGameObject(), label, { 0.0f, size.y * 0.5f - 10.0f }, { size.x - 2.0f, 18.0f }, 14.0f);
		}

		buttons.emplace_back(code, Lamp{ box });
	};

	addButton(PadButton::LEFT_SHOULDER, { SHOULDER_INSET, 24.0f }, { TRIGGER_WIDTH, 24.0f }, "pad-button", "LB");
	addButton(PadButton::RIGHT_SHOULDER, { PAD_WIDTH - SHOULDER_INSET - TRIGGER_WIDTH, 24.0f }, { TRIGGER_WIDTH, 24.0f }, "pad-button", "RB");

	addButton(PadButton::DPAD_UP, { 127.0f, 166.0f }, { 28.0f, 30.0f }, "pad-button", nullptr);
	addButton(PadButton::DPAD_DOWN, { 127.0f, 222.0f }, { 28.0f, 30.0f }, "pad-button", nullptr);
	addButton(PadButton::DPAD_LEFT, { 99.0f, 195.0f }, { 30.0f, 28.0f }, "pad-button", nullptr);
	addButton(PadButton::DPAD_RIGHT, { 153.0f, 195.0f }, { 30.0f, 28.0f }, "pad-button", nullptr);

	addButton(PadButton::Y, { 330.0f, 76.0f }, { FACE_SIZE, FACE_SIZE }, "pad-face", "Y");
	addButton(PadButton::X, { 296.0f, 108.0f }, { FACE_SIZE, FACE_SIZE }, "pad-face", "X");
	addButton(PadButton::B, { 364.0f, 108.0f }, { FACE_SIZE, FACE_SIZE }, "pad-face", "B");
	addButton(PadButton::A, { 330.0f, 140.0f }, { FACE_SIZE, FACE_SIZE }, "pad-face", "A");

	addButton(PadButton::BACK, { 150.0f, 108.0f }, { 36.0f, 18.0f }, "pad-button", nullptr);
	addButton(PadButton::GUIDE, { 196.0f, 76.0f }, { 28.0f, 28.0f }, "pad-face", nullptr);
	addButton(PadButton::START, { 234.0f, 108.0f }, { 36.0f, 18.0f }, "pad-button", nullptr);
}

void ControllerViewComponent::UpdateButtons(const ControllerInputDevice* controller)
{
	for (auto& [code, lamp] : buttons)
	{
		lamp.Set(controller != nullptr && DeviceUtils::IsDown(controller->GetButtonState(code)));
	}
}

void ControllerViewComponent::UpdateSticks(const ControllerInputDevice* controller)
{
	for (auto& stick : sticks)
	{
		auto offset = Vector2F::Zero;

		if (controller != nullptr)
		{
			offset = Vector2F(
				controller->GetAxisState(stick.horizontal).value,
				controller->GetAxisState(stick.vertical).value);
		}

		stick.knob.Set(controller != nullptr && DeviceUtils::IsDown(controller->GetButtonState(stick.click)));

		auto position = stick.rest + offset * STICK_TRAVEL;

		if ((position - stick.shown).Magnitude() > 0.25f && stick.knob.box != nullptr)
		{
			stick.shown = position;
			stick.knob.box->SetAnchoredPosition(position);
		}
	}
}

void ControllerViewComponent::UpdateTriggers(const ControllerInputDevice* controller)
{
	for (auto& trigger : triggers)
	{
		auto value = controller != nullptr ? controller->GetAxisState(trigger.axis).value : 0.0f;

		if (std::abs(value - trigger.shown) > 0.005f && trigger.fill != nullptr)
		{
			trigger.shown = value;
			trigger.fill->SetSizeDelta({ TRIGGER_WIDTH * value, TRIGGER_HEIGHT });
		}
	}
}

void ControllerViewComponent::UpdateStatus(const ControllerInputDevice* controller)
{
	auto message = controller != nullptr
		? "Connected: " + controller->Name()
		: std::string("No controller - plug one in any time");

	if (message != shownStatus && status != nullptr)
	{
		shownStatus = message;
		status->SetText(message);
	}
}

void ControllerViewComponent::Init()
{
	devices = &DeviceUtils::GetDevices(*this);
}

void ControllerViewComponent::Update(float deltaTime)
{
	auto* controller = devices->CurrentController();

	UpdateButtons(controller);
	UpdateSticks(controller);
	UpdateTriggers(controller);
	UpdateStatus(controller);
}

void ControllerViewComponent::Build(float width, float top)
{
	auto self = GetGameObject();
	auto origin = Vector2F((width - PAD_WIDTH) * 0.5f, top);

	UIFactory::CreateBox(self, origin + Vector2F(0.0f, 56.0f), { PAD_WIDTH, 210.0f }, "pad-body");

	// Later objects draw on top
	BuildTriggers(origin);
	BuildSticks(origin);
	BuildButtons(origin);

	status = UIFactory::CreateLabel(self, "", { 8.0f, top + 280.0f }, { width - 16.0f, 20.0f }, 14.0f, DIM_COLOR);
}