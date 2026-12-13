#include "Components/Settings/SettingsFormComponent.h"
#include "Constants/UI/Palette.h"
#include "Utilities/Settings/PlayerSettingsIO.h"
#include <Engine/ECS/System/Scene/SceneManager.h>


using namespace DF2D::Core;
using namespace DF2D::Engine;


SettingsFormComponent::SettingsFormComponent(const PlayerSettings& settings, const std::vector<Vector2I>& resolutions)
	: settings(settings),
	resolutions(resolutions)
{
}

void SettingsFormComponent::ShowStatus(const char* message, bool needsAttention)
{
	if (!statusText)
		return;

	statusText->SetText(message);
	statusText->SetColor(needsAttention ? Constants::Palette::ACCENT_COLOR : Constants::Palette::MUTED_COLOR);
}

SettingsWidgets& SettingsFormComponent::GetWidgets()
{
	return widgets;
}

const PlayerSettings& SettingsFormComponent::GetSettings() const
{
	return settings;
}

const std::vector<Vector2I>& SettingsFormComponent::GetResolutions() const
{
	return resolutions;
}

int SettingsFormComponent::GetResolutionIndex() const
{
	for (size_t i = 0; i < resolutions.size(); ++i)
	{
		if (resolutions[i].x == settings.resolutionWidth && resolutions[i].y == settings.resolutionHeight)
			return static_cast<int>(i);
	}

	return 0;
}

void SettingsFormComponent::SetStatusText(const ComponentHandle<Text>& text)
{
	statusText = text;
}

void SettingsFormComponent::SelectResolution(int index)
{
	if (index < 0 || index >= static_cast<int>(resolutions.size()))
		return;

	settings.resolutionWidth = resolutions[index].x;
	settings.resolutionHeight = resolutions[index].y;

	MarkUnsaved();
}

void SettingsFormComponent::Save()
{
	PlayerSettingsIO::Save(settings);
	PlayerSettingsIO::Apply(SceneManager::GetCoreContext(), settings);

	ShowStatus("Settings saved.", false);
}

void SettingsFormComponent::ResetToDefaults()
{
	settings = PlayerSettings{};

	if (widgets.masterVolume)
	{
		widgets.masterVolume->SetValue(settings.masterVolume * 100.0f);
	}

	if (widgets.musicVolume)
	{
		widgets.musicVolume->SetValue(settings.musicVolume * 100.0f);
	}

	if (widgets.sfxVolume)
	{
		widgets.sfxVolume->SetValue(settings.sfxVolume * 100.0f);
	}

	if (widgets.fullscreen)
	{
		widgets.fullscreen->SetIsOn(settings.fullscreen);
	}

	if (widgets.resolution)
	{
		widgets.resolution->SetSelectedIndex(GetResolutionIndex());
	}

	if (widgets.playerName)
	{
		widgets.playerName->SetText(settings.playerName);
	}

	// Last, because setting the widgets marks the page unsaved
	ShowStatus("Restored defaults (not saved yet).", true);
}

void SettingsFormComponent::MarkUnsaved()
{
	ShowStatus("Unsaved changes.", true);
}