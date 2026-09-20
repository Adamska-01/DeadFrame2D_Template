#pragma once
#include <nlohmann/json.hpp>
#include <string>


/**
 * @brief Player-editable settings, persisted to disk by SettingsScene across executions.
 */
struct SettingsData
{
	float masterVolume = 1.0f;

	float musicVolume = 1.0f;

	float sfxVolume = 1.0f;

	bool fullscreen = false;

	/**
	 * @brief The render/window resolution, in pixels.
	 */
	int resolutionWidth = 1920;

	int resolutionHeight = 1080;

	std::string playerName = "Player";


	NLOHMANN_DEFINE_TYPE_INTRUSIVE(
		SettingsData,
		masterVolume,
		musicVolume,
		sfxVolume,
		fullscreen,
		resolutionWidth,
		resolutionHeight,
		playerName)
};