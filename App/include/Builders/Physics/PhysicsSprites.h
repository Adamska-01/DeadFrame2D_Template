#pragma once
#include <Core/Math/Vector2.h>
#include <string>


/**
 * @brief Textures for the Physics showcase, painted in code so each matches its collider's size.
 * Each function returns the texture path.
 */
namespace PhysicsSprites
{
	/** @brief A box with a light border, so you can see it tumble. */
	std::string Box();

	std::string Ball();

	/** @brief A wall or ramp. Painted per size, because stretching would thin the border. */
	std::string Slab(const DF2D::Core::Vector2I& size);

	/** @brief The outer walls as one picture, so the corners have no seams. */
	std::string Frame(const DF2D::Core::Vector2I& size, int thickness);

	/** @brief The launch pad. Chevrons show it is not a wall. */
	std::string BoostPad(const DF2D::Core::Vector2I& size);
}