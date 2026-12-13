#include "Utilities/Math/ColorUtils.h"


using namespace DF2D::Core;


namespace ColorUtils
{
	Color Mix(const Color& from, const Color& to, float amount)
	{
		auto color = Color::Lerp(from, to, amount);
		color.a = 255;

		return color;
	}
}