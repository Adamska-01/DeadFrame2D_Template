#include "Builders/Particles/ParticleDockBuilder.h"
#include "Constants/UI/Palette.h"
#include "Scenes/ExampleScene.h"
#include "Utilities/Scene/SceneSetup.h"
#include "Utilities/UI/UIFactory.h"
#include <Engine/Blueprints/UI/SliderBlueprint.h>
#include <Engine/ECS/Component/UI/Layout/HorizontalLayoutGroup.h>
#include <Engine/ECS/System/Scene/SceneManager.h>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Data;
using namespace Constants::Palette;
using namespace Constants::ParticlesLayout;


namespace
{
	constexpr float DOCK_PADDING = 32.0f;

	constexpr float INTRO_WIDTH = 360.0f;

	constexpr float COLUMN_GAP = 40.0f;

	constexpr float ACTIONS_WIDTH = 380.0f;

	constexpr float ROW_HEIGHT = 32.0f;

	constexpr float ROW_PITCH = 48.0f;

	constexpr float LABEL_WIDTH = 114.0f;

	constexpr float ROW_GAP = 16.0f;

	/** @brief Room for the slider's number: a 12dp gap and a 56dp column. */
	constexpr float SLIDER_VALUE_RESERVE = 68.0f;

	constexpr float SLIDER_HEIGHT = 20.0f;

	constexpr float TOGGLE_SIZE = 22.0f;


	/** @brief A percentage slider bound to one modifier. */
	void CreateModifierSlider(
		const ObjectHandle<GameObject>& dock,
		const std::string& label,
		const Vector2F& position,
		float sliderWidth,
		const Vector2F& percentRange,
		float ParticleModifiers::* modifier,
		const ComponentHandle<ParticleLanesComponent>& lanes)
	{
		auto row = UIFactory::CreateElement(dock, position,
			{ LABEL_WIDTH + ROW_GAP + sliderWidth + SLIDER_VALUE_RESERVE, ROW_HEIGHT });
		row->GetComponent<RectTransform>()->AddClass("row");
		row->AddComponent<HorizontalLayoutGroup>()->SetSpacing(ROW_GAP);

		// Shorter than the row, so it centres against the slider
		UIFactory::CreateText(row, { LABEL_WIDTH, ROW_HEIGHT * 0.6f }, label, 16.0f, LABEL_COLOR);

		auto blueprint = GameObject::Instantiate<SliderBlueprint>(
			Vector2F(sliderWidth, SLIDER_HEIGHT), percentRange.x, percentRange.y, 100.0f);
		blueprint->SetParent(row);
		blueprint->SetValueSuffix("%");

		auto slider = blueprint->GetSlider();
		slider->OnValueChanged.AddHandle(slider, [lanes, modifier](float percent)
		{
			lanes->SetModifier(modifier, percent / 100.0f);
		});

		lanes->AddSlider(slider);
	}

	void CreateIntro(const ObjectHandle<GameObject>& dock)
	{
		auto heading = UIFactory::CreateLabel(dock, "All emitters", { DOCK_PADDING, 32.0f }, { INTRO_WIDTH, 22.0f },
			14.0f, MUTED_COLOR, TextAlignment::LEFT);
		heading->GetGameObject()->GetComponent<RectTransform>()->AddClass("dock-heading");

		UIFactory::CreateLabel(dock, "Scales each preset's own values.", { DOCK_PADDING, 72.0f }, { INTRO_WIDTH, 20.0f },
			16.0f, LABEL_COLOR, TextAlignment::LEFT);
		UIFactory::CreateLabel(dock, "100% is how the scene opened.", { DOCK_PADDING, 96.0f }, { INTRO_WIDTH, 20.0f },
			16.0f, LABEL_COLOR, TextAlignment::LEFT);
		UIFactory::CreateLabel(dock, "Emission applies to continuous ones.", { DOCK_PADDING, 144.0f }, { INTRO_WIDTH, 18.0f },
			14.0f, DIM_COLOR, TextAlignment::LEFT);
	}

	/** @brief Two columns of sliders, with the auto burst toggle under them. */
	void CreateControls(
		const ObjectHandle<GameObject>& dock,
		float actionsLeft,
		const ComponentHandle<ParticleLanesComponent>& lanes)
	{
		auto left = DOCK_PADDING + INTRO_WIDTH + COLUMN_GAP;
		auto cellWidth = (actionsLeft - COLUMN_GAP - left - COLUMN_GAP) * 0.5f;
		auto sliderWidth = cellWidth - LABEL_WIDTH - ROW_GAP - SLIDER_VALUE_RESERVE;
		auto secondColumn = left + cellWidth + COLUMN_GAP;
		auto firstRow = 36.0f;
		auto secondRow = firstRow + ROW_PITCH;

		CreateModifierSlider(dock, "Emission", { left, firstRow }, sliderWidth,
			{ 0.0f, 200.0f }, &ParticleModifiers::emission, lanes);
		CreateModifierSlider(dock, "Particle size", { secondColumn, firstRow }, sliderWidth,
			{ 25.0f, 150.0f }, &ParticleModifiers::size, lanes);
		CreateModifierSlider(dock, "Speed", { left, secondRow }, sliderWidth,
			{ 25.0f, 150.0f }, &ParticleModifiers::speed, lanes);
		CreateModifierSlider(dock, "Gravity", { secondColumn, secondRow }, sliderWidth,
			{ -100.0f, 200.0f }, &ParticleModifiers::gravity, lanes);

		auto autoTop = secondRow + ROW_PITCH;

		UIFactory::CreateLabel(dock, "Auto burst", { left, autoTop + 6.0f }, { LABEL_WIDTH, 20.0f },
			16.0f, LABEL_COLOR, TextAlignment::LEFT);

		auto toggle = UIFactory::CreateElement(dock, { left + LABEL_WIDTH + ROW_GAP, autoTop + 5.0f }, { TOGGLE_SIZE, TOGGLE_SIZE })
			->AddComponent<Toggle>();
		toggle->SetIsOn(true);
		toggle->OnValueChanged.AddHandle(toggle, [lanes](bool isOn) { lanes->RestartAutoBurst(isOn); });

		lanes->SetAutoBurstToggle(toggle);
	}

	void CreateActions(
		const ObjectHandle<GameObject>& canvasObject,
		const ObjectHandle<GameObject>& dock,
		float left,
		const ComponentHandle<ParticleLanesComponent>& lanes)
	{
		auto burstBlueprint = UIFactory::CreateButton(dock, "Burst", { left, 32.0f }, { ACTIONS_WIDTH, 64.0f });
		burstBlueprint->GetComponent<RectTransform>()->AddClass("primary");

		auto burstButton = burstBlueprint->GetButton();
		burstButton->OnClick.AddHandle(burstButton, [lanes]() { lanes->BurstAll(); });

		auto halfWidth = (ACTIONS_WIDTH - CARD_GAP) * 0.5f;

		auto resetButton = UIFactory::CreateButton(dock, "Reset", { left, 116.0f }, { halfWidth, 52.0f })->GetButton();
		resetButton->OnClick.AddHandle(resetButton, [lanes]() { lanes->Reset(); });

		auto backButton = UIFactory::CreateButton(dock, "Back", { left + halfWidth + CARD_GAP, 116.0f }, { halfWidth, 52.0f })
			->GetButton();
		backButton->OnClick.AddHandle(backButton, []() { SceneManager::LoadScene<ExampleScene>(); });

		SceneSetup::AddMenuNavigation(canvasObject, burstButton);
	}
}


namespace ParticleDockBuilder
{
	void Build(
		const ObjectHandle<GameObject>& canvasObject,
		const Vector2F& canvasSize,
		const ComponentHandle<ParticleLanesComponent>& lanes)
	{
		auto dockWidth = canvasSize.x - SCREEN_MARGIN * 2.0f;

		auto dockRect = UIFactory::CreateBox(canvasObject,
			{ SCREEN_MARGIN, canvasSize.y - SCREEN_MARGIN - DOCK_HEIGHT },
			{ dockWidth, DOCK_HEIGHT },
			"card");
		dockRect->AddClass("particle-dock");

		auto dock = dockRect->GetGameObject();
		auto actionsLeft = dockWidth - DOCK_PADDING - ACTIONS_WIDTH;

		CreateIntro(dock);
		CreateControls(dock, actionsLeft, lanes);
		CreateActions(canvasObject, dock, actionsLeft, lanes);
	}
}