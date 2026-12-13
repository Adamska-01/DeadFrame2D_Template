#include "Constants/UI/Palette.h"
#include "Constants/UI/PreviewStyle.h"
#include "Showcases/PreviewSprites.h"
#include "Utilities/Rendering/PixelImage.h"


using namespace DF2D::Core;
using namespace Constants::Palette;
using namespace Constants::PreviewStyle;


namespace
{
	constexpr Color BOX_BORDER_COLOR{ 0xc8, 0xc8, 0xd0, 255 };

	constexpr Color KEY_BORDER_COLOR{ 0x44, 0x44, 0x4e, 255 };

	constexpr int BORDER_THICKNESS = 2;


	std::string RegisterSquare(const Color& fill, const Color& border)
	{
		PixelImage image({ BODY_SIZE, BODY_SIZE });
		image.DrawBorderedRect(fill, border, BORDER_THICKNESS);

		return image.Register();
	}
}


namespace PreviewSprites
{
	std::string Ball()
	{
		PixelImage image({ BODY_SIZE, BODY_SIZE });
		image.DrawDisc(ACCENT_COLOR);

		return image.Register();
	}

	std::string Box()
	{
		return RegisterSquare(BOX_COLOR, BOX_BORDER_COLOR);
	}

	std::string Key(bool isLit)
	{
		if (isLit)
			return RegisterSquare(ACCENT_COLOR, ACCENT_COLOR);

		return RegisterSquare(BOX_COLOR, KEY_BORDER_COLOR);
	}
}