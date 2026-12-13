#pragma once
#include <Core/Math/Vector2.h>


/** @brief The playable rectangle, in world coordinates. */
struct PlaygroundBounds
{
	DF2D::Core::Vector2F min;

	DF2D::Core::Vector2F max;
};