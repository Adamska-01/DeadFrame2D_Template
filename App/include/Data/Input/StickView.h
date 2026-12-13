#pragma once
#include "Utilities/UI/Lamp.h"
#include <Core/Math/Vector2.h>
#include <Models/Input/Controls/ControllerAxisCode.h>
#include <Models/Input/Controls/ControllerButtonCode.h>


/** @brief An on-screen thumbstick and the controls it reads. */
struct StickView
{
	DF2D::Models::ControllerAxisCode horizontal;

	DF2D::Models::ControllerAxisCode vertical;

	/** @brief Lights up when the stick is clicked. */
	Lamp knob;

	DF2D::Models::ControllerButtonCode click;

	/** @brief The knob's centre and current position. */
	DF2D::Core::Vector2F rest;

	DF2D::Core::Vector2F shown;
};