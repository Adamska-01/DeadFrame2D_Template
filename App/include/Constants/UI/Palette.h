#pragma once
#include <Core/Math/Color.h>


/** @brief The colours every screen of the application shares. */
namespace Constants::Palette
{
	inline constexpr DF2D::Core::Color TEXT_COLOR{ 0xe8, 0xe8, 0xec, 255 };

	inline constexpr DF2D::Core::Color LABEL_COLOR{ 0xc8, 0xc8, 0xd0, 255 };

	inline constexpr DF2D::Core::Color MUTED_COLOR{ 0x9a, 0x9a, 0xa4, 255 };

	inline constexpr DF2D::Core::Color DIM_COLOR{ 0x6a, 0x6a, 0x74, 255 };

	inline constexpr DF2D::Core::Color ACCENT_COLOR{ 0xe0, 0xa0, 0x30, 255 };

	inline constexpr DF2D::Core::Color EDGE_COLOR{ 0x33, 0x33, 0x3d, 255 };
}