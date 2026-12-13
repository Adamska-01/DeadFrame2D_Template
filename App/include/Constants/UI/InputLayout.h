#pragma once


/** @brief The Input showcase's page, in canvas units, for a 1920x1080 canvas and centred on any other. */
namespace Constants::InputLayout
{
	inline constexpr float PAGE_WIDTH = 1920.0f;

	inline constexpr float PAGE_HEIGHT = 1080.0f;

	inline constexpr float MARGIN = 40.0f;

	/** @brief The playground, at the top of the page. */
	inline constexpr float STAGE_TOP = 112.0f;

	inline constexpr float STAGE_HEIGHT = 500.0f;

	/** @brief The cards of things to try, inside the bottom of the playground. */
	inline constexpr float DISCOVERY_TOP = STAGE_TOP + STAGE_HEIGHT - 62.0f;
}