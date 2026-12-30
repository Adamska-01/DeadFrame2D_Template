#pragma once
#include <string_view>


namespace Constants::Paths
{
	namespace Folders
	{
		inline constexpr std::string_view SAVE_DATA = "App/Saved";
	}

	namespace Files
	{
		inline constexpr std::string_view PLAYER_SETTINGS = "App/Saved/Settings.json";

		inline constexpr std::string_view THEME_STYLESHEET = "App/Assets/UI/theme.rcss";

		inline constexpr std::string_view EXAMPLE_STYLESHEET = "App/Assets/UI/example.rcss";

		inline constexpr std::string_view SETTINGS_STYLESHEET = "App/Assets/UI/settings.rcss";

		inline constexpr std::string_view BLUEPRINT_STYLESHEET = "App/Assets/UI/blueprint.rcss";

		inline constexpr std::string_view COROUTINES_STYLESHEET = "App/Assets/UI/coroutines.rcss";

		inline constexpr std::string_view UI_SHOWCASE_STYLESHEET = "App/Assets/UI/ui-showcase.rcss";

		inline constexpr std::string_view PARTICLES_STYLESHEET = "App/Assets/UI/particles.rcss";

		inline constexpr std::string_view MENU_STYLESHEET = "App/Assets/UI/menu.rcss";

		inline constexpr std::string_view INPUT_STYLESHEET = "App/Assets/UI/input.rcss";

		inline constexpr std::string_view PLAYGROUND_CONTROLS = "App/Assets/Input/PlaygroundControls.json";

		inline constexpr std::string_view PARTICLE_DOT = "App/Assets/Particles/dot.png";
	}
}