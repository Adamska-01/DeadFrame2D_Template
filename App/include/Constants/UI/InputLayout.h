#pragma once


/** @brief Input showcase layout, in canvas units for 1920x1080. Centred on other sizes. */
namespace Constants::InputLayout
{
	inline constexpr float PAGE_WIDTH = 1920.0f;

	inline constexpr float PAGE_HEIGHT = 1080.0f;

	inline constexpr float MARGIN = 40.0f;

	inline constexpr float STAGE_TOP = 112.0f;

	inline constexpr float STAGE_HEIGHT = 500.0f;

	/** @brief Cards sit inside the bottom of the playground. */
	inline constexpr float DISCOVERY_TOP = STAGE_TOP + STAGE_HEIGHT - 62.0f;
}