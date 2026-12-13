#pragma once
#include <Core/Math/Vector2.h>


/** @brief Where the Blueprint showcase's sheet goes. */
struct SheetLayout
{
	/** @brief Centre, in world coordinates. */
	DF2D::Core::Vector2F center;

	/** @brief Top-left corner, in screen pixels. */
	DF2D::Core::Vector2F topLeft;

	DF2D::Core::Vector2I size;

	/** @brief Canvas units to pixels. */
	float uiScale = 1.0f;

	/** @brief Space between instances. Smaller on a small sheet. */
	float instanceSpacing = 0.0f;
};