#pragma once


/**
 * @brief A stage on the left, a sidebar on the right.
 *
 * All in canvas units, which the canvas scales with the render target.
 */
namespace Constants::SidebarLayout
{
	/** @brief The one margin used everywhere: screen edge to content, and stage to sidebar. */
	inline constexpr float SCREEN_MARGIN = 40.0f;

	/** @brief Roughly a quarter of the reference width, which leaves the stage two thirds of the screen. */
	inline constexpr float SIDEBAR_WIDTH = 520.0f;

	inline constexpr float SIDEBAR_PADDING = 32.0f;

	/** @brief The `.card` hairline. The sidebar is border-box, so this comes out of its width. */
	inline constexpr float SIDEBAR_BORDER = 1.0f;

	inline constexpr float CONTENT_WIDTH = SIDEBAR_WIDTH - (SIDEBAR_PADDING + SIDEBAR_BORDER) * 2.0f;

	/** @brief How far the sidebar's content sits from the right and bottom edges of the screen. */
	inline constexpr float CONTENT_INSET = SCREEN_MARGIN + SIDEBAR_BORDER + SIDEBAR_PADDING;

	/** @brief Gap between neighbouring items; a section break is this either side of a spacer. */
	inline constexpr float ITEM_SPACING = 12.0f;

	inline constexpr float SECTION_SPACER = 16.0f;

	inline constexpr float TITLE_HEIGHT = 52.0f;

	inline constexpr float HEADING_HEIGHT = 22.0f;

	inline constexpr float ROW_HEIGHT = 32.0f;

	inline constexpr float ROW_GAP = 16.0f;

	/** @brief SliderBlueprint hangs its number off the right of the bar: a 12dp gap, then a 56dp column. */
	inline constexpr float SLIDER_VALUE_RESERVE = 68.0f;

	inline constexpr float SLIDER_HEIGHT = 20.0f;

	inline constexpr float TOGGLE_SIZE = 22.0f;
}