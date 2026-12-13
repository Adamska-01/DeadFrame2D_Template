#pragma once
#include "Data/Settings/SettingsWidgets.h"
#include "Models/Settings/PlayerSettings.h"
#include <Core/Math/Vector2.h>
#include <Engine/ECS/Component/UI/Text.h>
#include <Engine/ECS/Entity/Component/Core/GameComponent.h>
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>
#include <vector>


/** @brief Holds the settings being edited and shows whether they are saved. */
class SettingsFormComponent : public DF2D::Engine::GameComponent
{
	TYPE_INFO(SettingsFormComponent, DF2D::Engine::GameComponent);


private:
	PlayerSettings settings;

	/** @brief The available resolutions. The save file stores pixels, the dropdown an index. */
	std::vector<DF2D::Core::Vector2I> resolutions;

	DF2D::Engine::ComponentHandle<DF2D::Engine::Text> statusText;

	SettingsWidgets widgets;


	void ShowStatus(const char* message, bool needsAttention);


public:
	SettingsFormComponent(const PlayerSettings& settings, const std::vector<DF2D::Core::Vector2I>& resolutions);


	/** @brief The widgets showing the settings, set by the page builder. */
	SettingsWidgets& GetWidgets();

	const PlayerSettings& GetSettings() const;

	const std::vector<DF2D::Core::Vector2I>& GetResolutions() const;

	/** @brief Index of the saved resolution, or 0 if it is not listed. */
	int GetResolutionIndex() const;

	void SetStatusText(const DF2D::Engine::ComponentHandle<DF2D::Engine::Text>& text);

	/** @brief Changes one setting and marks the page unsaved. */
	template <typename T>
	void Edit(T PlayerSettings::* setting, const T& value);

	void SelectResolution(int index);

	/** @brief Saves and applies the settings. */
	void Save();

	/** @brief Shows the defaults, without saving. */
	void ResetToDefaults();

	void MarkUnsaved();
};


template <typename T>
inline void SettingsFormComponent::Edit(T PlayerSettings::* setting, const T& value)
{
	settings.*setting = value;

	MarkUnsaved();
}