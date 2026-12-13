#include "Constants/Paths/AppPaths.h"
#include "Utilities/Settings/PlayerSettingsIO.h"
#include <Core/Context/Systems/Audio/AudioManager.h>
#include <Core/Context/Systems/Rendering/Renderer.h>
#include <Core/Context/Systems/Window/Window.h>
#include <Data/Systems/Window/WindowMode.h>
#include <filesystem>
#include <string>
#include <Utilities/IO/Serialization/JsonSerializer.h>


using namespace DF2D::Core;
using namespace DF2D::Data;


namespace PlayerSettingsIO
{
	bool HasSaveFile()
	{
		return std::filesystem::exists(Constants::Paths::Files::PLAYER_SETTINGS);
	}

	PlayerSettings Load()
	{
		if (!HasSaveFile())
			return PlayerSettings{};

		try
		{
			return DF2D::Utilities::JsonSerializer::DeserializeFromFile<PlayerSettings>(Constants::Paths::Files::PLAYER_SETTINGS);
		}
		catch (const std::exception&)
		{
			return PlayerSettings{};
		}
	}

	void Save(const PlayerSettings& value)
	{
		std::filesystem::create_directories(Constants::Paths::Folders::SAVE_DATA);

		DF2D::Utilities::JsonSerializer::SerializeToFile(value, std::string(Constants::Paths::Files::PLAYER_SETTINGS));
	}

	void Apply(const CoreContext& coreCtx, const PlayerSettings& value)
	{
		coreCtx.audioManager->SetMasterVolume(value.masterVolume);
		coreCtx.audioManager->SetMusicVolume(value.musicVolume);
		coreCtx.audioManager->SetSFXVolume(value.sfxVolume, -1);

		coreCtx.window->SetWindowMode(value.fullscreen ? WindowMode::FULLSCREEN : WindowMode::WINDOWED);

		if (value.resolutionWidth <= 0 || value.resolutionHeight <= 0)
			return;

		auto resolution = Vector2I(value.resolutionWidth, value.resolutionHeight);

		// Window and render target stay the same size
		coreCtx.window->SetResolution(resolution);
		coreCtx.renderer->SetResolutionTarget(resolution);
	}
}