#pragma once
#include <string>


/** @brief Textures for the menu previews. Each returns a texture path. */
namespace PreviewSprites
{
	/** @brief A soft-edged amber disc. */
	std::string Ball();

	/** @brief A bordered square. */
	std::string Box();

	/** @brief A key cap, amber while held. */
	std::string Key(bool isLit);
}