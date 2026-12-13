#pragma once
#include "Components/Input/InputViewCommon.h"
#include <array>
#include <Engine/ECS/Entity/Component/Core/GameComponent.h>
#include <Models/Input/Controls/ControllerAxisCode.h>
#include <Models/Input/Controls/ControllerButtonCode.h>
#include <string>
#include <utility>
#include <vector>


/**
 * @brief A drawing of a gamepad: buttons, d-pad, both sticks and both triggers.
 *
 * Says whether a controller is connected and which one, and rests when there is none.
 */
class ControllerViewComponent : public DF2D::Engine::GameComponent
{
	TYPE_INFO(ControllerViewComponent, DF2D::Engine::GameComponent);


private:
	DF2D::Core::IInputDeviceProvider* devices = nullptr;

	struct Stick
	{
		DF2D::Models::ControllerAxisCode horizontal;

		DF2D::Models::ControllerAxisCode vertical;

		/** @brief The knob lights when the stick is clicked. */
		InputView::Lamp knob;

		DF2D::Models::ControllerButtonCode click;

		/** @brief Where the knob rests, and where it was last put. */
		DF2D::Core::Vector2F rest;

		DF2D::Core::Vector2F shown;
	};

	struct Trigger
	{
		DF2D::Models::ControllerAxisCode axis;

		DF2D::Engine::ComponentHandle<DF2D::Engine::RectTransform> fill;

		float shown = 0.0f;
	};


	std::vector<std::pair<DF2D::Models::ControllerButtonCode, InputView::Lamp>> buttons;

	std::array<Stick, 2> sticks;

	std::array<Trigger, 2> triggers;

	DF2D::Engine::ComponentHandle<DF2D::Engine::Text> status;

	std::string shownStatus;


public:
	/** @brief Draws the pad inside this object, whose width is given so it can be centred. */
	void Build(float width, float top);

	virtual void Init() override;

	virtual void Update(float deltaTime) override;
};