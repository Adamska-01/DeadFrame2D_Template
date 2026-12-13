#pragma once


/** @brief Layout of a stage with a sidebar on its right, in canvas units. */
namespace Constants::SidebarLayout
{
	/** @brief The margin around the stage and sidebar, and between them. */
	inline constexpr float SCREEN_MARGIN = 40.0f;

	/** @brief About a quarter of the screen width. */
	inline constexpr float SIDEBAR_WIDTH = 520.0f;

	inline constexpr float SIDEBAR_PADDING = 32.0f;

	/** @brief Card border width. It counts inside the sidebar's width. */
	inline constexpr float SIDEBAR_BORDER = 1.0f;

	inline constexpr float CONTENT_WIDTH = SIDEBAR_WIDTH - (SIDEBAR_PADDING + SIDEBAR_BORDER) * 2.0f;

	/** @brief Space from the content to the screen's right and bottom edges. */
	inline constexpr float CONTENT_INSET = SCREEN_MARGIN + SIDEBAR_BORDER + SIDEBAR_PADDING;

	/** @brief Gap between items. Section breaks get it above and below a spacer. */
	inline constexpr float ITEM_SPACING = 12.0f;

	inline constexpr float SECTION_SPACER = 16.0f;

	inline constexpr float TITLE_HEIGHT = 52.0f;

	inline constexpr float HEADING_HEIGHT = 22.0f;

	inline constexpr float ROW_HEIGHT = 32.0f;

	inline constexpr float ROW_GAP = 16.0f;

	/** @brief Room for the slider's number: a 12dp gap and a 56dp column. */
	inline constexpr float SLIDER_VALUE_RESERVE = 68.0f;

	inline constexpr float SLIDER_HEIGHT = 20.0f;

	inline constexpr float TOGGLE_SIZE = 22.0f;
}