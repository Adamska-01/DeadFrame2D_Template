#pragma once
#include <Core/Math/Color.h>


/** @brief What the menu's previews share. */
namespace Constants::PreviewStyle
{
	inline constexpr DF2D::Core::Color WINDOW_COLOR{ 0x0e, 0x0f, 0x13, 255 };

	/** @brief How far above the window's bottom edge the ground of a preview is. */
	inline constexpr float FLOOR_INSET = 32.0f;

	/** @brief Width and height of the generated boxes, balls and keys, in pixels. */
	inline constexpr int BODY_SIZE = 48;

	inline constexpr DF2D::Core::Color BOX_COLOR{ 0x3a, 0x3a, 0x44, 255 };
}