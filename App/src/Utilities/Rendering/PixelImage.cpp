#include "Utilities/Rendering/PixelImage.h"
#include <algorithm>
#include <cmath>
#include <Core/Context/Systems/Graphics/TextureManager.h>
#include <Engine/ECS/System/Scene/SceneManager.h>
#include <Utilities/Debugging/Guards.h>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Utilities;


PixelImage::PixelImage(const Vector2I& size)
	: size(size),
	pixels(static_cast<size_t>(size.x) * static_cast<size_t>(size.y) * 4)
{
}

void PixelImage::SetPixel(int x, int y, const Color& color, float coverage)
{
	auto offset = static_cast<size_t>(y * size.x + x) * 4;

	pixels[offset + 0] = color.r;
	pixels[offset + 1] = color.g;
	pixels[offset + 2] = color.b;
	pixels[offset + 3] = static_cast<uint8_t>(static_cast<float>(color.a) * coverage);
}

void PixelImage::DrawDisc(const Color& color, float thickness)
{
	auto radius = static_cast<float>(size.x) * 0.5f;

	for (auto y = 0; y < size.y; ++y)
	{
		for (auto x = 0; x < size.x; ++x)
		{
			auto distance = std::hypot(x + 0.5f - radius, y + 0.5f - radius);

			// Soften the rim by one pixel to avoid jagged edges
			auto coverage = std::clamp(radius - distance, 0.0f, 1.0f);

			if (thickness > 0.0f)
			{
				coverage *= std::clamp(distance - (radius - thickness), 0.0f, 1.0f);
			}

			if (coverage <= 0.0f)
				continue;

			SetPixel(x, y, color, coverage);
		}
	}
}

void PixelImage::DrawBorderedRect(const Color& fill, const Color& border, int borderThickness)
{
	for (auto y = 0; y < size.y; ++y)
	{
		for (auto x = 0; x < size.x; ++x)
		{
			auto isBorder = x < borderThickness
				|| y < borderThickness
				|| x >= size.x - borderThickness
				|| y >= size.y - borderThickness;

			SetPixel(x, y, isBorder ? border : fill);
		}
	}
}

std::string PixelImage::Register() const
{
	auto* textureManager = Guard::AgainstNullAssignment(SceneManager::GetCoreContext().textureManager, NAME_OF(textureManager));

	return textureManager->RegisterGeneratedTexture(pixels, size);
}

const Vector2I& PixelImage::GetSize() const
{
	return size;
}