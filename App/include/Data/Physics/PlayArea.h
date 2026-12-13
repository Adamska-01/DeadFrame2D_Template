#pragma once


/**
 * @brief The inside of the Physics pen, in world units.
 *
 * Based on the render target, so it fits any resolution.
 */
struct PlayArea
{
	/** @brief Centre X of the pen. Left of the screen centre, to make room for the sidebar. */
	float centerX = 0.0f;

	float halfWidth = 0.0f;

	/** @brief Bodies drop from just below this. */
	float topY = 0.0f;

	/** @brief Top of the floor. */
	float floorY = 0.0f;
};
