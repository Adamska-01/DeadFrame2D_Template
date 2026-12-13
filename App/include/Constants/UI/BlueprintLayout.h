#pragma once
#include <cstddef>


namespace Constants::BlueprintLayout
{
	/** @brief Maximum number of blueprint instances that can be shown at once. */
	inline constexpr size_t MAX_INSTANCES = 5;

	// Starting values used by both the controls and the stations
	inline constexpr int INITIAL_COUNT = 3;

	inline constexpr float INITIAL_SIZE_PERCENT = 100.0f;

	inline constexpr float INITIAL_SPIN = 90.0f;

	inline constexpr float INITIAL_SWING = 40.0f;
}