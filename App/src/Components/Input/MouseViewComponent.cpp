#include "Components/Input/MouseViewComponent.h"
#include "Constants/UI/Palette.h"
#include "Utilities/Input/DeviceUtils.h"
#include "Utilities/UI/UIFactory.h"
#include <algorithm>
#include <cmath>
#include <Core/Context/Systems/Input/Devices/Abstractions/IInputDeviceProvider.h>
#include <Core/Context/Systems/Input/Devices/DeviceTypes/MouseInputDevice.h>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using MouseButton = DF2D::Models::MouseButtonCode;


namespace
{
	constexpr float BODY_WIDTH = 150.0f;

	constexpr float BODY_HEIGHT = 224.0f;

	constexpr float PAD_SIZE = 92.0f;

	constexpr float DOT_SIZE = 14.0f;

	constexpr float SCROLL_GLOW_SECONDS = 0.18f;

	/** @brief Movement per frame that pushes the dot to the pad's edge. */
	constexpr float MOTION_RANGE = 30.0f;
}


void MouseViewComponent::BuildButtons(float centerX, float top)
{
	auto self = GetGameObject();
	auto left = centerX - BODY_WIDTH * 0.5f;

	auto addButton = [&](MouseButton code, const Vector2F& position, const Vector2F& size, const char* className)
	{
		buttons.emplace_back(code, Lamp{ UIFactory::CreateBox(self, position, size, className) });
	};

	// Buttons follow the body's curve, leaving a gap for the wheel
	constexpr float INSET = 7.0f;
	constexpr float CHANNEL = 24.0f;
	constexpr float CLICK_WIDTH = BODY_WIDTH * 0.5f - INSET - CHANNEL * 0.5f;
	constexpr float CLICK_HEIGHT = 92.0f;

	addButton(MouseButton::LEFT, { left + INSET, top + INSET }, { CLICK_WIDTH, CLICK_HEIGHT }, "mouse-left");
	addButton(MouseButton::RIGHT, { centerX + CHANNEL * 0.5f, top + INSET }, { CLICK_WIDTH, CLICK_HEIGHT }, "mouse-right");
	addButton(MouseButton::MIDDLE, { centerX - 8.0f, top + 26.0f }, { 16.0f, 44.0f }, "mouse-wheel");

	// Thumb buttons overlap the straight side
	addButton(MouseButton::X2, { left - 6.0f, top + 76.0f }, { 8.0f, 32.0f }, "mouse-side");
	addButton(MouseButton::X1, { left - 6.0f, top + 112.0f }, { 8.0f, 32.0f }, "mouse-side");

	scrollUp.box = UIFactory::CreateBox(self, { centerX - 8.0f, top + 10.0f }, { 16.0f, 12.0f }, "mouse-notch");
	scrollDown.box = UIFactory::CreateBox(self, { centerX - 8.0f, top + 74.0f }, { 16.0f, 12.0f }, "mouse-notch");
}

void MouseViewComponent::BuildMotionPad(float centerX, float top)
{
	auto self = GetGameObject();

	UIFactory::CreateBox(self, { centerX - PAD_SIZE * 0.5f, top }, { PAD_SIZE, PAD_SIZE }, "well");

	padCenter = { centerX - DOT_SIZE * 0.5f, top + (PAD_SIZE - DOT_SIZE) * 0.5f };
	motionDot = UIFactory::CreateBox(self, padCenter, { DOT_SIZE, DOT_SIZE }, "knob");
}

void MouseViewComponent::UpdateWheel(const MouseInputDevice& mouse, float deltaTime)
{
	auto wheel = mouse.GetWheelDelta().y;

	if (wheel > 0.0f)
	{
		scrollUpTime = SCROLL_GLOW_SECONDS;
	}
	else if (wheel < 0.0f)
	{
		scrollDownTime = SCROLL_GLOW_SECONDS;
	}

	scrollUpTime -= deltaTime;
	scrollDownTime -= deltaTime;

	scrollUp.Set(scrollUpTime > 0.0f);
	scrollDown.Set(scrollDownTime > 0.0f);
}

void MouseViewComponent::UpdateMotion(const MouseInputDevice& mouse, float deltaTime)
{
	// Smoothed so the dot does not jitter
	auto delta = mouse.GetMouseDelta();
	auto aim = Vector2F(
		std::clamp(delta.x / MOTION_RANGE, -1.0f, 1.0f),
		std::clamp(delta.y / MOTION_RANGE, -1.0f, 1.0f));

	motion += (aim - motion) * std::min(1.0f, deltaTime * 14.0f);

	auto position = padCenter + motion * ((PAD_SIZE - DOT_SIZE) * 0.5f);

	if (motionDot == nullptr || (position - shownPosition).Magnitude() < 0.25f)
		return;

	shownPosition = position;
	motionDot->SetAnchoredPosition(position);
}

void MouseViewComponent::Init()
{
	devices = &DeviceUtils::GetDevices(*this);
}

void MouseViewComponent::Update(float deltaTime)
{
	auto* mouse = devices->Mouse();

	for (auto& [code, lamp] : buttons)
	{
		lamp.Set(DeviceUtils::IsDown(mouse->GetButtonState(code)));
	}

	UpdateWheel(*mouse, deltaTime);
	UpdateMotion(*mouse, deltaTime);
}

void MouseViewComponent::Build(float centerX, float top)
{
	auto self = GetGameObject();

	UIFactory::CreateBox(self, { centerX - BODY_WIDTH * 0.5f, top }, { BODY_WIDTH, BODY_HEIGHT }, "mouse-body");

	BuildButtons(centerX, top);
	BuildMotionPad(centerX, top + 116.0f);

	UIFactory::CreateLabel(self, "move, click, scroll", { centerX - 130.0f, top + BODY_HEIGHT + 14.0f },
		{ 260.0f, 20.0f }, 14.0f, Constants::Palette::DIM_COLOR);
}