#pragma once
#include <string_view>


/**
 * @brief App-level paths.
 */
namespace Constants::Paths
{
	namespace Folders
	{
		inline constexpr std::string_view SAVE_DATA = "App/Saved";
	}

	namespace Files
	{
		inline constexpr std::string_view PLAYER_SETTINGS = "App/Saved/Settings.json";
	}
}