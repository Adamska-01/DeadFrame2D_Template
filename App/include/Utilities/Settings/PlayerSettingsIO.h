#pragma once
#include "Models/Settings/PlayerSettings.h"
#include <Data/Systems/CoreContext.h>


/** @brief Loads, saves and applies player settings. */
namespace PlayerSettingsIO
{
	bool HasSaveFile();

	/** @brief Uses the defaults if there is no save file. */
	PlayerSettings Load();

	void Save(const PlayerSettings& value);

	/** @brief Applies them to audio and the window. */
	void Apply(const DF2D::Data::CoreContext& coreCtx, const PlayerSettings& value);
}