#include "Components/Input/MouseViewComponent.h"
#include <algorithm>
#include <cmath>
#include <Core/Context/Systems/Input/Devices/Abstractions/IInputDeviceProvider.h>
#include <Core/Context/Systems/Input/Devices/DeviceTypes/MouseInputDevice.h>
#include <Core/Context/Systems/Input/Input.h>
#include <Engine/ECS/System/Scene/SceneManager.h>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using Button = DF2D::Models::MouseButtonCode;


namespace
{
	constexpr float BODY_WIDTH = 150.0f;
	constexpr float BODY_HEIGHT = 224.0f;
	constexpr float PAD_SIZE = 92.0f;
	constexpr float DOT_SIZE = 14.0f;
	constexpr float SCROLL_GLOW_SECONDS = 0.18f;

	/** @brief Mouse counts per frame that push the dot to the edge of the pad. */
	constexpr float MOTION_RANGE = 30.0f;
}


void MouseViewComponent::Build(float centerX, float top)
{
	auto self = GetGameObject();
	auto left = centerX - BODY_WIDTH * 0.5f;

	InputView::CreateBox(self, { left, top }, { BODY_WIDTH, BODY_HEIGHT }, "mouse-body");

	auto addButton = [&](Button code, const Vector2F& position, const Vector2F& size, const char* className)
	{
		buttons.emplace_back(code, InputView::Lamp{ InputView::CreateBox(self, position, size, className) });
	};

	// The click buttons follow the body's curve at an even inset, with a channel between them for the wheel
	constexpr float INSET = 7.0f;
	constexpr float CHANNEL = 24.0f;
	constexpr float CLICK_WIDTH = BODY_WIDTH * 0.5f - INSET - CHANNEL * 0.5f;
	constexpr float CLICK_HEIGHT = 92.0f;

	addButton(Button::LEFT, { left + INSET, top + INSET }, { CLICK_WIDTH, CLICK_HEIGHT }, "mouse-left");
	addButton(Button::RIGHT, { centerX + CHANNEL * 0.5f, top + INSET }, { CLICK_WIDTH, CLICK_HEIGHT }, "mouse-right");
	addButton(Button::MIDDLE, { centerX - 8.0f, top + 26.0f }, { 16.0f, 44.0f }, "mouse-wheel");

	// Thumb buttons sit on the straight part of the side, half in the outline
	addButton(Button::X2, { left - 6.0f, top + 76.0f }, { 8.0f, 32.0f }, "mouse-side");
	addButton(Button::X1, { left - 6.0f, top + 112.0f }, { 8.0f, 32.0f }, "mouse-side");

	scrollUp.box = InputView::CreateBox(self, { centerX - 8.0f, top + 10.0f }, { 16.0f, 12.0f }, "mouse-notch");
	scrollDown.box = InputView::CreateBox(self, { centerX - 8.0f, top + 74.0f }, { 16.0f, 12.0f }, "mouse-notch");

	auto padTop = top + 116.0f;

	InputView::CreateBox(self, { centerX - PAD_SIZE * 0.5f, padTop }, { PAD_SIZE, PAD_SIZE }, "well");
	padCenter = { centerX - DOT_SIZE * 0.5f, padTop + (PAD_SIZE - DOT_SIZE) * 0.5f };
	motionDot = InputView::CreateBox(self, padCenter, { DOT_SIZE, DOT_SIZE }, "knob");

	InputView::CreateLabel(self, "move, click, scroll", { centerX - 130.0f, top + BODY_HEIGHT + 14.0f },
		{ 260.0f, 20.0f }, 14.0f, InputView::DIM_COLOR);
}

void MouseViewComponent::Init()
{
	devices = &InputView::GetDevices(*this);
}

void MouseViewComponent::Update(float deltaTime)
{
	auto* mouse = devices->Mouse();

	for (auto& [code, lamp] : buttons)
	{
		lamp.Set(InputView::IsDown(mouse->GetButtonState(code)));
	}

	auto wheel = mouse->GetWheelDelta().y;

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

	// Eased towards the current speed, so the dot reads as a direction rather than jitter
	auto delta = mouse->GetMouseDelta();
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