#pragma once
#include <Core/Math/Color.h>


/** @brief Shared by the menu previews. */
namespace Constants::PreviewStyle
{
	inline constexpr DF2D::Core::Color WINDOW_COLOR{ 0x0e, 0x0f, 0x13, 255 };

	/** @brief Height of a preview's ground above the bottom of the window. */
	inline constexpr float FLOOR_INSET = 32.0f;

	/** @brief Size of the generated preview sprites, in pixels. */
	inline constexpr int BODY_SIZE = 48;

	inline constexpr DF2D::Core::Color BOX_COLOR{ 0x3a, 0x3a, 0x44, 255 };
}