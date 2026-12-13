#include "Builders/Settings/SettingsPagesBuilder.h"
#include "Builders/Settings/SettingsRowBuilder.h"
#include "Constants/UI/SettingsLayout.h"
#include "Utilities/UI/UIFactory.h"
#include <cmath>
#include <Engine/Blueprints/UI/SliderBlueprint.h>
#include <Engine/ECS/Component/UI/Layout/VerticalLayoutGroup.h>
#include <string>
#include <vector>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace Constants::SettingsLayout;


namespace
{
	constexpr float PAGE_SPACING = 20.0f;

	/** @brief Room for the slider's number: a 12dp gap and a 56dp column. */
	constexpr float VALUE_RESERVE = 68.0f;

	// All controls share one width and column
	constexpr float CONTROL_WIDTH = PAGE_WIDTH - 380.0f - 32.0f - VALUE_RESERVE;

	constexpr float CONTROL_HEIGHT = 36.0f;

	constexpr float SLIDER_HEIGHT = 20.0f;

	constexpr float TOGGLE_SIZE = 24.0f;


	void CreateLanguagePage(const ObjectHandle<GameObject>& page)
	{
		SettingsRowBuilder::CreateHeading(page, "Interface");

		auto row = SettingsRowBuilder::CreateRow(page, "Language", "Cosmetic: nothing is translated.");

		auto dropdown = UIFactory::CreateElement(row, { CONTROL_WIDTH, CONTROL_HEIGHT })->AddComponent<Dropdown>();
		dropdown->SetOptions({ "English", "French", "German" });
		dropdown->SetSelectedIndex(0);
	}

	/** @brief For a page with no settings yet. */
	void CreatePlaceholderPage(const ObjectHandle<GameObject>& page, const std::string& heading, const std::string& message)
	{
		SettingsRowBuilder::CreateHeading(page, heading);
		SettingsRowBuilder::CreateNote(page, message);
	}

	void CreateFullscreenRow(const ObjectHandle<GameObject>& page, const ComponentHandle<SettingsFormComponent>& form)
	{
		auto row = SettingsRowBuilder::CreateRow(page, "Fullscreen", "Fill the whole display.");

		auto toggle = UIFactory::CreateElement(row, { TOGGLE_SIZE, TOGGLE_SIZE })->AddComponent<Toggle>();
		toggle->SetIsOn(form->GetSettings().fullscreen);
		toggle->OnValueChanged.AddHandle(toggle, [form](bool isOn) { form->Edit(&PlayerSettings::fullscreen, isOn); });

		form->GetWidgets().fullscreen = toggle;
	}

	void CreateResolutionRow(const ObjectHandle<GameObject>& page, const ComponentHandle<SettingsFormComponent>& form)
	{
		auto row = SettingsRowBuilder::CreateRow(page, "Resolution", "Applied when you save.");

		std::vector<std::string> labels;

		for (const auto& resolution : form->GetResolutions())
		{
			labels.push_back(std::to_string(resolution.x) + " x " + std::to_string(resolution.y));
		}

		auto dropdown = UIFactory::CreateElement(row, { CONTROL_WIDTH, CONTROL_HEIGHT })->AddComponent<Dropdown>();
		dropdown->SetOptions(labels);
		dropdown->SetSelectedIndex(form->GetResolutionIndex());
		dropdown->OnValueChanged.AddHandle(dropdown, [form](int index) { form->SelectResolution(index); });

		form->GetWidgets().resolution = dropdown;
	}

	void CreateScreenPage(const ObjectHandle<GameObject>& page, const ComponentHandle<SettingsFormComponent>& form)
	{
		SettingsRowBuilder::CreateHeading(page, "Display");

		CreateFullscreenRow(page, form);
		CreateResolutionRow(page, form);
	}

	/** @brief A volume slider row. */
	ComponentHandle<Slider> CreateVolumeRow(
		const ObjectHandle<GameObject>& page,
		const std::string& label,
		const std::string& description,
		float PlayerSettings::* volume,
		const ComponentHandle<SettingsFormComponent>& form)
	{
		auto row = SettingsRowBuilder::CreateRow(page, label, description);

		// The slider moves in whole steps. Anything in between gets snapped and reported as a change,
		// which would mark the page unsaved as soon as it opens.
		auto percentage = std::round(form->GetSettings().*volume * 100.0f);

		auto blueprint = GameObject::Instantiate<SliderBlueprint>(
			Vector2F(CONTROL_WIDTH, SLIDER_HEIGHT), 0.0f, 100.0f, percentage);
		blueprint->SetParent(row);
		blueprint->SetValueSuffix("%");

		auto slider = blueprint->GetSlider();
		slider->OnValueChanged.AddHandle(slider, [form, volume](float value) { form->Edit(volume, value / 100.0f); });

		return slider;
	}

	void CreateSoundPage(const ObjectHandle<GameObject>& page, const ComponentHandle<SettingsFormComponent>& form)
	{
		SettingsRowBuilder::CreateHeading(page, "Volume");

		form->GetWidgets().masterVolume = CreateVolumeRow(page, "Master", "Overall level for everything.",
			&PlayerSettings::masterVolume, form);
		form->GetWidgets().musicVolume = CreateVolumeRow(page, "Music", "Background tracks.",
			&PlayerSettings::musicVolume, form);
		form->GetWidgets().sfxVolume = CreateVolumeRow(page, "Effects", "Short sound effects.",
			&PlayerSettings::sfxVolume, form);
	}

	void CreateOtherPage(const ObjectHandle<GameObject>& page, const ComponentHandle<SettingsFormComponent>& form)
	{
		SettingsRowBuilder::CreateHeading(page, "Profile");

		auto row = SettingsRowBuilder::CreateRow(page, "Player name", "Up to 20 characters.");

		auto field = UIFactory::CreateElement(row, { CONTROL_WIDTH, CONTROL_HEIGHT })->AddComponent<InputField>();
		field->SetPlaceholder("Player name");
		field->SetMaxLength(20);
		field->SetText(form->GetSettings().playerName);
		field->OnValueChanged.AddHandle(field, [form](const std::string& value)
		{
			form->Edit(&PlayerSettings::playerName, value);
		});

		form->GetWidgets().playerName = field;

		SettingsRowBuilder::CreateNote(page, "Anything that doesn't belong to a specific category lives here.");
	}

	ObjectHandle<GameObject> CreatePage(
		const ObjectHandle<GameObject>& contentCard,
		SettingsTab tab,
		const ComponentHandle<SettingsTabsComponent>& tabs)
	{
		auto page = UIFactory::CreateElement(contentCard, { PAGE_WIDTH, PAGE_HEIGHT });
		page->AddComponent<VerticalLayoutGroup>()->SetSpacing(PAGE_SPACING);

		tabs->SetPage(tab, page);

		return page;
	}
}


namespace SettingsPagesBuilder
{
	void Build(
		const ObjectHandle<GameObject>& contentCard,
		const ComponentHandle<SettingsFormComponent>& form,
		const ComponentHandle<SettingsTabsComponent>& tabs)
	{
		CreateLanguagePage(CreatePage(contentCard, SettingsTab::LANGUAGE, tabs));

		CreatePlaceholderPage(CreatePage(contentCard, SettingsTab::GAME, tabs), "Game",
			"No game-specific settings in this template: there is no game here, just a showcase.");

		CreatePlaceholderPage(CreatePage(contentCard, SettingsTab::CAMERA, tabs), "Camera",
			"No camera settings in this template: every demo scene uses one fixed camera.");

		CreateScreenPage(CreatePage(contentCard, SettingsTab::SCREEN, tabs), form);
		CreateSoundPage(CreatePage(contentCard, SettingsTab::SOUND, tabs), form);
		CreateOtherPage(CreatePage(contentCard, SettingsTab::OTHER, tabs), form);
	}
}