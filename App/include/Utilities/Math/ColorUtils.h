#pragma once
#include <Core/Math/Color.h>


namespace ColorUtils
{
	/** @brief Blends two colours. The result is always opaque. */
	DF2D::Core::Color Mix(const DF2D::Core::Color& from, const DF2D::Core::Color& to, float amount);
}