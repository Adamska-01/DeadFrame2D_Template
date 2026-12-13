#include "Builders/Physics/PhysicsSprites.h"
#include "Constants/Physics/PhysicsShowcaseSizes.h"
#include "Constants/UI/Palette.h"
#include "Utilities/Rendering/PixelImage.h"
#include <algorithm>
#include <cmath>


using namespace DF2D::Core;
using namespace Constants::PhysicsShowcaseSizes;


namespace
{
	const Color BOX_FILL_COLOR{ 0x4e, 0x5d, 0x7e, 255 };

	const Color BOX_BORDER_COLOR{ 0x9f, 0xb2, 0xd4, 255 };

	// Darker than the bodies, so it reads as scenery
	const Color LEVEL_FILL_COLOR{ 0x24, 0x28, 0x33, 255 };

	const Color LEVEL_BORDER_COLOR{ 0x4a, 0x52, 0x66, 255 };

	const Color PAD_FILL_COLOR{ 0x3a, 0x2c, 0x12, 255 };

	constexpr int BOX_BORDER_THICKNESS = 3;

	constexpr int LEVEL_BORDER_THICKNESS = 2;

	constexpr float PAD_CHEVRON_THICKNESS = 3.0f;
}


namespace PhysicsSprites
{
	std::string Box()
	{
		auto size = static_cast<int>(BOX_SIZE);

		PixelImage image({ size, size });
		image.DrawBorderedRect(BOX_FILL_COLOR, BOX_BORDER_COLOR, BOX_BORDER_THICKNESS);

		return image.Register();
	}

	std::string Ball()
	{
		auto size = static_cast<int>(BALL_RADIUS * 2.0f);

		PixelImage image({ size, size });
		image.DrawDisc(Constants::Palette::ACCENT_COLOR);

		return image.Register();
	}

	std::string Slab(const Vector2I& size)
	{
		PixelImage image(size);
		image.DrawBorderedRect(LEVEL_FILL_COLOR, LEVEL_BORDER_COLOR, LEVEL_BORDER_THICKNESS);

		return image.Register();
	}

	std::string Frame(const Vector2I& size, int thickness)
	{
		PixelImage image(size);

		for (auto y = 0; y < size.y; ++y)
		{
			for (auto x = 0; x < size.x; ++x)
			{
				// Distance to the nearest edge
				auto depth = std::min({ x, size.x - 1 - x, y, size.y - 1 - y });

				if (depth >= thickness)
					continue;

				auto isBorder = depth < LEVEL_BORDER_THICKNESS || depth >= thickness - LEVEL_BORDER_THICKNESS;

				image.SetPixel(x, y, isBorder ? LEVEL_BORDER_COLOR : LEVEL_FILL_COLOR);
			}
		}

		return image.Register();
	}

	std::string BoostPad(const Vector2I& size)
	{
		PixelImage image(size);

		// A chevron is twice as wide as it is tall, giving 45 degree strokes
		auto cellWidth = static_cast<float>(size.y) * 2.0f;

		for (auto y = 0; y < size.y; ++y)
		{
			for (auto x = 0; x < size.x; ++x)
			{
				// Distance from the middle, where the tip is
				auto fromApex = std::fabs(std::fmod(static_cast<float>(x), cellWidth) - cellWidth * 0.5f);
				auto isChevron = std::fabs(static_cast<float>(y) - fromApex) < PAD_CHEVRON_THICKNESS;

				image.SetPixel(x, y, isChevron ? Constants::Palette::ACCENT_COLOR : PAD_FILL_COLOR);
			}
		}

		return image.Register();
	}
}