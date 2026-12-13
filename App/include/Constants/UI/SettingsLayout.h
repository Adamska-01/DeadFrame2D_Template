#pragma once


/**
 * @brief Settings page layout, in canvas units.
 *
 * GRID_GAP is the only gap between its parts.
 */
namespace Constants::SettingsLayout
{
	inline constexpr float SHELL_WIDTH = 1280.0f;

	inline constexpr float GRID_GAP = 32.0f;

	/** @brief Card border width. It counts inside the card's size. */
	inline constexpr float CARD_BORDER = 1.0f;

	/** @brief The category card. */
	inline constexpr float SIDEBAR_WIDTH = 320.0f;

	/** @brief Set apart from the tabs, so a tall card does not stretch them. */
	inline constexpr float BODY_HEIGHT = 600.0f;

	inline constexpr float CONTENT_CARD_WIDTH = SHELL_WIDTH - SIDEBAR_WIDTH - GRID_GAP;

	inline constexpr float CONTENT_PADDING = 40.0f;

	inline constexpr float PAGE_WIDTH = CONTENT_CARD_WIDTH - (CONTENT_PADDING + CARD_BORDER) * 2.0f;

	inline constexpr float PAGE_HEIGHT = BODY_HEIGHT - (CONTENT_PADDING + CARD_BORDER) * 2.0f;
}