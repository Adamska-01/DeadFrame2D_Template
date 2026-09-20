#pragma once
#include <array>
#include <Core/Math/Vector2.h>
#include <Data/SettingsData.h>
#include <Engine/Blueprints/UI/SliderBlueprint.h>
#include <Engine/ECS/Component/UI/Button.h>
#include <Engine/ECS/Component/UI/Dropdown.h>
#include <Engine/ECS/Component/UI/InputField.h>
#include <Engine/ECS/Component/UI/Slider.h>
#include <Engine/ECS/Component/UI/Text.h>
#include <Engine/ECS/Component/UI/Toggle.h>
#include <Engine/ECS/Component/UI/UINavigator.h>
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <Engine/ECS/System/Scene/Scene.h>
#include <string>
#include <vector>


/**
 * @brief Options menu showcasing the widget set and RCSS styling.
 *
 * All pages are created once and switching tabs only changes their visibility.
 * Settings are applied and saved when the player selects Save.
 */
class SettingsScene : public DF2D::Engine::Scene
{
private:
	enum class Tab
	{
		LANGUAGE,
		GAME,
		CAMERA,
		SCREEN,
		SOUND,
		OTHER,

		COUNT
	};


	static constexpr size_t TAB_COUNT = static_cast<size_t>(Tab::COUNT);


	SettingsData settings;

	/**
	 * @brief Whether the initial tab has been selected.
	 *
	 * The first selection is deferred until Update() so it runs after page initialization.
	 */
	bool initialTabSelected = false;

	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> panelObject;

	std::array<DF2D::Engine::ComponentHandle<DF2D::Engine::Button>, TAB_COUNT> tabButtons;

	std::array<DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>, TAB_COUNT> pages;

	DF2D::Engine::ComponentHandle<DF2D::Engine::Slider> masterVolumeSlider;

	DF2D::Engine::ComponentHandle<DF2D::Engine::Slider> musicVolumeSlider;

	DF2D::Engine::ComponentHandle<DF2D::Engine::Slider> sfxVolumeSlider;

	DF2D::Engine::ComponentHandle<DF2D::Engine::Toggle> fullscreenToggle;

	DF2D::Engine::ComponentHandle<DF2D::Engine::Dropdown> resolutionDropdown;

	DF2D::Engine::ComponentHandle<DF2D::Engine::InputField> playerNameField;

	std::vector<DF2D::Core::Vector2I> availableResolutions;

	DF2D::Engine::ComponentHandle<DF2D::Engine::Text> statusText;

	DF2D::Engine::ComponentHandle<DF2D::Engine::UINavigator> navigatorHandle;

	/** @brief The volume sliders, kept so Cancel can back any of them out of editing mode. */
	std::vector<DF2D::Engine::ObjectHandle<DF2D::Engine::SliderBlueprint>> volumeSliders;

	std::string tickUnfilledTexturePath;

	std::string tickFilledTexturePath;


	/** @brief Writes the current settings to disk. */
	void Save();

	/** @brief Flags the status line as having unsaved changes; called by every control's OnValueChanged. */
	void MarkUnsaved();

	/** @brief Restores every system and every page's widgets to the default settings. */
	void ResetToDefaults();

	/** @brief Shows the page for `tab` and hides the rest, highlighting its sidebar button. */
	void SelectTab(Tab tab);

	/** @brief Index into availableResolutions matching settings' current resolution, or 0 if none does. */
	int IndexOfCurrentResolution() const;

	/** @brief Creates the (initially hidden) page for `tab` and fills it via `build`. */
	template <typename BuildFn>
	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> CreatePage(Tab tab, BuildFn&& build);

	void BuildLanguagePage(const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& page);

	void BuildGamePage(const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& page);

	void BuildCameraPage(const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& page);

	void BuildScreenPage(const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& page);

	void BuildSoundPage(const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& page);

	void BuildOtherPage(const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& page);

	/** @brief A page with nothing to show yet: a single explanatory line. */
	void BuildPlaceholderPage(const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& page, const std::string& message);

	/** @brief One sidebar entry; selecting it switches the visible page. */
	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> CreateTabButton(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& parent,
		const std::string& text,
		Tab tab);

	/** @brief Creates a row with a label and a control area. */
	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> CreateRow(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& parent,
		const std::string& label);

	/** @brief Generates and registers the tick-pattern textures the volume sliders are drawn with. */
	void GenerateVolumeTickTextures();

	/**
	 * @brief Spawns a SliderBlueprint into `row`, tracks it in `volumeSliders`, and returns its
	 * underlying Slider for the caller's own OnValueChanged binding.
	 */
	DF2D::Engine::ComponentHandle<DF2D::Engine::Slider> CreateVolumeSlider(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& row,
		float initialPercent);


public:
	SettingsScene() = default;

	virtual ~SettingsScene() override = default;


	virtual void Enter() override;

	virtual void Update(float deltaTime) override;
};