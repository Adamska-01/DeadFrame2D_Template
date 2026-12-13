#include "Components/Input/KeyboardViewComponent.h"
#include <Core/Context/Systems/Input/Devices/Abstractions/IInputDeviceProvider.h>
#include <Core/Context/Systems/Input/Devices/DeviceTypes/KeyboardInputDevice.h>
#include <Core/Context/Systems/Input/Input.h>
#include <Engine/ECS/System/Scene/SceneManager.h>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using Key = DF2D::Models::KeyboardKeyCode;


namespace
{
	constexpr float UNIT = 52.0f;
	constexpr float GAP = 5.0f;

	/** @brief One key, placed in key units from the keyboard's top-left corner. */
	struct KeyCap
	{
		Key code;

		const char* label;

		float column;

		float row;

		float width = 1.0f;
	};

	const KeyCap LAYOUT[] =
	{
		{ Key::ESCAPE, "Esc", 0, 0 },
		{ Key::F1, "F1", 2, 0 }, { Key::F2, "F2", 3, 0 }, { Key::F3, "F3", 4, 0 }, { Key::F4, "F4", 5, 0 },
		{ Key::F5, "F5", 6.25f, 0 }, { Key::F6, "F6", 7.25f, 0 }, { Key::F7, "F7", 8.25f, 0 }, { Key::F8, "F8", 9.25f, 0 },
		{ Key::F9, "F9", 10.5f, 0 }, { Key::F10, "F10", 11.5f, 0 }, { Key::F11, "F11", 12.5f, 0 }, { Key::F12, "F12", 13.5f, 0 },

		{ Key::GRAVE, "`", 0, 1.2f }, { Key::NUM_1, "1", 1, 1.2f }, { Key::NUM_2, "2", 2, 1.2f }, { Key::NUM_3, "3", 3, 1.2f },
		{ Key::NUM_4, "4", 4, 1.2f }, { Key::NUM_5, "5", 5, 1.2f }, { Key::NUM_6, "6", 6, 1.2f }, { Key::NUM_7, "7", 7, 1.2f },
		{ Key::NUM_8, "8", 8, 1.2f }, { Key::NUM_9, "9", 9, 1.2f }, { Key::NUM_0, "0", 10, 1.2f }, { Key::MINUS, "-", 11, 1.2f },
		{ Key::EQUALS, "=", 12, 1.2f }, { Key::BACKSPACE, "Back", 13, 1.2f, 1.5f },

		{ Key::TAB, "Tab", 0, 2.2f, 1.5f }, { Key::Q, "Q", 1.5f, 2.2f }, { Key::W, "W", 2.5f, 2.2f }, { Key::E, "E", 3.5f, 2.2f },
		{ Key::R, "R", 4.5f, 2.2f }, { Key::T, "T", 5.5f, 2.2f }, { Key::Y, "Y", 6.5f, 2.2f }, { Key::U, "U", 7.5f, 2.2f },
		{ Key::I, "I", 8.5f, 2.2f }, { Key::O, "O", 9.5f, 2.2f }, { Key::P, "P", 10.5f, 2.2f }, { Key::LEFT_BRACKET, "[", 11.5f, 2.2f },
		{ Key::RIGHT_BRACKET, "]", 12.5f, 2.2f }, { Key::BACKSLASH, "\\", 13.5f, 2.2f },

		{ Key::CAPS_LOCK, "Caps", 0, 3.2f, 1.75f }, { Key::A, "A", 1.75f, 3.2f }, { Key::S, "S", 2.75f, 3.2f }, { Key::D, "D", 3.75f, 3.2f },
		{ Key::F, "F", 4.75f, 3.2f }, { Key::G, "G", 5.75f, 3.2f }, { Key::H, "H", 6.75f, 3.2f }, { Key::J, "J", 7.75f, 3.2f },
		{ Key::K, "K", 8.75f, 3.2f }, { Key::L, "L", 9.75f, 3.2f }, { Key::SEMICOLON, ";", 10.75f, 3.2f }, { Key::APOSTROPHE, "'", 11.75f, 3.2f },
		{ Key::ENTER, "Enter", 12.75f, 3.2f, 1.75f },

		{ Key::LSHIFT, "Shift", 0, 4.2f, 2.25f }, { Key::Z, "Z", 2.25f, 4.2f }, { Key::X, "X", 3.25f, 4.2f }, { Key::C, "C", 4.25f, 4.2f },
		{ Key::V, "V", 5.25f, 4.2f }, { Key::B, "B", 6.25f, 4.2f }, { Key::N, "N", 7.25f, 4.2f }, { Key::M, "M", 8.25f, 4.2f },
		{ Key::COMMA, ",", 9.25f, 4.2f }, { Key::PERIOD, ".", 10.25f, 4.2f }, { Key::SLASH, "/", 11.25f, 4.2f },
		{ Key::RSHIFT, "Shift", 12.25f, 4.2f, 2.25f },

		{ Key::LCTRL, "Ctrl", 0, 5.2f, 1.5f }, { Key::LGUI, "Win", 1.5f, 5.2f, 1.25f }, { Key::LALT, "Alt", 2.75f, 5.2f, 1.25f },
		{ Key::SPACE, "Space", 4.0f, 5.2f, 6.5f }, { Key::RALT, "Alt", 10.5f, 5.2f, 1.25f }, { Key::RGUI, "Win", 11.75f, 5.2f, 1.25f },
		{ Key::RCTRL, "Ctrl", 13.0f, 5.2f, 1.5f },

		{ Key::UP, "^", 15.9f, 4.2f }, { Key::LEFT, "<", 14.9f, 5.2f }, { Key::DOWN, "v", 15.9f, 5.2f }, { Key::RIGHT, ">", 16.9f, 5.2f }
	};
}


void KeyboardViewComponent::Build(const Vector2F& origin)
{
	auto self = GetGameObject();

	for (const auto& cap : LAYOUT)
	{
		auto size = Vector2F(cap.width * UNIT - GAP, UNIT - GAP);
		auto box = InputView::CreateBox(self, origin + Vector2F(cap.column * UNIT, cap.row * UNIT), size, "key");

		InputView::CreateLabel(box->GetGameObject(), cap.label, { 0.0f, size.y * 0.5f - 10.0f }, { size.x - 2.0f, 18.0f }, 14.0f);

		keys.emplace_back(cap.code, InputView::Lamp{ box });
	}
}

void KeyboardViewComponent::Init()
{
	devices = &InputView::GetDevices(*this);
}

void KeyboardViewComponent::Update(float deltaTime)
{
	auto* keyboard = devices->Keyboard();

	for (auto& [code, lamp] : keys)
	{
		lamp.Set(InputView::IsDown(keyboard->GetButtonState(code)));
	}
}