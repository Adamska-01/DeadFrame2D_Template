#pragma once
#include <Data/SettingsData.h>
#include <Data/Systems/CoreContext.h>


/**
 * @brief Loads, saves and applies player settings.
 *
 * Shared by Application and SettingsScene to keep settings handling in one place.
 */
namespace PlayerSettingsIO
{
	/** @brief Returns whether a save file exists. */
	bool HasSaveFile();

	/** @brief Loads settings from disk, using defaults if no save file exists. */
	SettingsData Load();

	/** @brief Saves settings to disk. */
	void Save(const SettingsData& value);

	/** @brief Applies settings to the audio and window systems. */
	void Apply(const DF2D::Data::CoreContext& coreCtx, const SettingsData& value);
}