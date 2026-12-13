#pragma once
#include <Core/Math/Color.h>
#include <Core/Math/Vector2.h>
#include <cstdint>
#include <string>
#include <vector>


/** @brief An image drawn in code and registered as a texture. Starts transparent. */
class PixelImage
{
private:
	DF2D::Core::Vector2I size;

	std::vector<uint8_t> pixels;


public:
	explicit PixelImage(const DF2D::Core::Vector2I& size);


	/** @param coverage: Scales alpha, for smooth edges. */
	void SetPixel(int x, int y, const DF2D::Core::Color& color, float coverage = 1.0f);

	/** @brief A soft disc, or a ring if a thickness is given. */
	void DrawDisc(const DF2D::Core::Color& color, float thickness = 0.0f);

	/** @brief Fills the image and adds a border. */
	void DrawBorderedRect(const DF2D::Core::Color& fill, const DF2D::Core::Color& border, int borderThickness);

	/** @brief Registers the image and returns its texture path. */
	std::string Register() const;

	const DF2D::Core::Vector2I& GetSize() const;
};