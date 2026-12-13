#pragma once
#include <cstddef>


/** @brief The Particle showcase's page, in canvas units. */
namespace Constants::ParticlesLayout
{
	inline constexpr size_t PRESET_COUNT = 5;

	inline constexpr float SCREEN_MARGIN = 40.0f;

	inline constexpr float DOCK_HEIGHT = 200.0f;

	inline constexpr float CARD_HEIGHT = 116.0f;

	inline constexpr float DOCK_GAP = 16.0f;

	inline constexpr float CARD_GAP = 12.0f;

	inline constexpr float CARD_PADDING = 16.0f;

	inline constexpr float ACTION_WIDTH = 110.0f;

	inline constexpr float METER_HEIGHT = 4.0f;

	/** @brief Seconds between bursts while auto burst is on. */
	inline constexpr float AUTO_BURST_INTERVAL = 1.4f;
}