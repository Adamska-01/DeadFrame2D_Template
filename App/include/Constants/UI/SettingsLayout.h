#pragma once


/**
 * @brief The Settings page, in canvas units: a title, two cards side by side, then a footer.
 *
 * One gap (GRID_GAP) separates all three bands and the two columns.
 */
namespace Constants::SettingsLayout
{
	inline constexpr float SHELL_WIDTH = 1280.0f;

	inline constexpr float GRID_GAP = 32.0f;

	/** @brief The `.card` hairline. Cards are border-box, so it comes out of their stated size. */
	inline constexpr float CARD_BORDER = 1.0f;

	/** @brief The category card. */
	inline constexpr float SIDEBAR_WIDTH = 320.0f;

	/** @brief Set on its own, not from the tabs, so the cards can be tall without the tabs stretching. */
	inline constexpr float BODY_HEIGHT = 600.0f;

	inline constexpr float CONTENT_CARD_WIDTH = SHELL_WIDTH - SIDEBAR_WIDTH - GRID_GAP;

	inline constexpr float CONTENT_PADDING = 40.0f;

	inline constexpr float PAGE_WIDTH = CONTENT_CARD_WIDTH - (CONTENT_PADDING + CARD_BORDER) * 2.0f;

	inline constexpr float PAGE_HEIGHT = BODY_HEIGHT - (CONTENT_PADDING + CARD_BORDER) * 2.0f;
}