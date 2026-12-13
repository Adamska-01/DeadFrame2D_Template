#pragma once
#include <nlohmann/json.hpp>
#include <string>


/** @brief Player settings, saved between runs. */
struct PlayerSettings
{
	float masterVolume = 1.0f;

	float musicVolume = 1.0f;

	float sfxVolume = 1.0f;

	bool fullscreen = false;

	/** @brief The render/window resolution, in pixels. */
	int resolutionWidth = 1920;

	int resolutionHeight = 1080;

	std::string playerName = "Player";


	NLOHMANN_DEFINE_TYPE_INTRUSIVE(
		PlayerSettings,
		masterVolume,
		musicVolume,
		sfxVolume,
		fullscreen,
		resolutionWidth,
		resolutionHeight,
		playerName)
};