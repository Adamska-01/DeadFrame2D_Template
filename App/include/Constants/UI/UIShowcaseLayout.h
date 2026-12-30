#pragma once


/** @brief Layout of the UI showcase page, in canvas units. */
namespace Constants::UIShowcaseLayout
{
	inline constexpr float PAGE_MARGIN = 40.0f;

	inline constexpr float HEADER_HEIGHT = 72.0f;

	/** @brief Below this the page scrolls sideways instead of squeezing the sections. */
	inline constexpr float MIN_SECTION_WIDTH = 1500.0f;

	/** @brief Scrollbar space: a 12dp gap plus the 10dp bar. */
	inline constexpr float SCROLLBAR_GUTTER = 22.0f;

	inline constexpr float SECTION_GAP = 24.0f;

	inline constexpr float SECTION_PADDING = 28.0f;

	inline constexpr float SECTION_ITEM_SPACING = 12.0f;

	inline constexpr float DESCRIPTION_HEIGHT = 44.0f;

	inline constexpr float CELL_GAP = 24.0f;

	inline constexpr float CAPTION_HEIGHT = 20.0f;

	inline constexpr float CAPTION_GAP = 8.0f;

	inline constexpr float LABEL_WIDTH = 120.0f;
}