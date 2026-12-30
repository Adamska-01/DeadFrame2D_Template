#include "Builders/Coroutines/CoroutineSidebarBuilder.h"
#include "Builders/Sidebar/SidebarBuilder.h"
#include "Components/Coroutines/CoroutineStatsComponent.h"
#include "Constants/UI/Palette.h"
#include "Constants/UI/SidebarLayout.h"
#include "Scenes/ExampleScene.h"
#include "Utilities/Scene/SceneSetup.h"
#include "Utilities/UI/UIFactory.h"
#include <Core/Context/Systems/Coroutines/CoroutineScheduler.h>
#include <Core/Services/Time/Abstractions/ITimeProvider.h>
#include <Engine/ECS/Component/UI/Layout/HorizontalLayoutGroup.h>
#include <Engine/ECS/Component/UI/Layout/VerticalLayoutGroup.h>
#include <Engine/ECS/System/Scene/SceneManager.h>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Data;
using namespace Constants::Palette;
using namespace Constants::SidebarLayout;


namespace
{
	constexpr float LABEL_WIDTH = 112.0f;

	constexpr int STAT_COUNT = 2;

	constexpr float STAT_HEIGHT = 50.0f;

	constexpr float STAT_WIDTH = (CONTENT_WIDTH - ROW_GAP * (STAT_COUNT - 1)) / STAT_COUNT;

	constexpr float PRIMARY_BUTTON_HEIGHT = 60.0f;

	constexpr float SECONDARY_BUTTON_HEIGHT = 52.0f;

	constexpr float BUTTON_BLOCK_HEIGHT = PRIMARY_BUTTON_HEIGHT + ITEM_SPACING + SECONDARY_BUTTON_HEIGHT;

	/** @brief The same gap as above the first heading. */
	constexpr float BUTTON_BLOCK_GAP = ITEM_SPACING + SECTION_SPACER + ITEM_SPACING;

	/** @brief Time scale range, as a percentage. Zero is left out because scaled waits would never end. */
	constexpr float MIN_TIME_SCALE = 10.0f;

	constexpr float MAX_TIME_SCALE = 200.0f;

	constexpr float DEFAULT_TIME_SCALE = 100.0f;


	void CreateControls(const ObjectHandle<GameObject>& sidebar, ITimeProvider* frameTimer)
	{
		SidebarBuilder::CreateSection(sidebar, "Time scale");

		// Only the lanes that wait in scaled time slow down. The unscaled one keeps its pace.
		SidebarBuilder::CreateSliderRow(sidebar, "Speed", LABEL_WIDTH, MIN_TIME_SCALE, MAX_TIME_SCALE, DEFAULT_TIME_SCALE, "%",
			[frameTimer](float value)
			{
				if (frameTimer == nullptr)
					return;

				frameTimer->SetTimeScale(value / 100.0f);
			});
	}

	/** @brief One live number. Returns the text showing its value. */
	ComponentHandle<Text> CreateStat(const ObjectHandle<GameObject>& statRow, const std::string& label)
	{
		auto stat = UIFactory::CreateElement(statRow, { STAT_WIDTH, STAT_HEIGHT });
		stat->AddComponent<VerticalLayoutGroup>()->SetSpacing(4.0f);

		auto labelText = UIFactory::CreateText(stat, { STAT_WIDTH, 16.0f }, label, 12.0f, MUTED_COLOR);
		labelText->GetGameObject()->GetComponent<RectTransform>()->AddClass("stat-label");

		return UIFactory::CreateText(stat, { STAT_WIDTH, 30.0f }, "", 22.0f);
	}

	void CreateStats(const ObjectHandle<GameObject>& sidebar, CoroutineScheduler* scheduler, ITimeProvider* frameTimer)
	{
		SidebarBuilder::CreateSection(sidebar, "Live");

		auto statRow = UIFactory::CreateElement(sidebar, { CONTENT_WIDTH, STAT_HEIGHT });
		statRow->AddComponent<HorizontalLayoutGroup>()->SetSpacing(ROW_GAP);

		auto tasksText = CreateStat(statRow, "Active tasks");
		auto timeScaleText = CreateStat(statRow, "Time scale");

		sidebar->AddComponent<CoroutineStatsComponent>(scheduler, frameTimer, tasksText, timeScaleText);
	}

	// Parented to the canvas so they stay at the bottom of the sidebar
	void CreateActionButtons(const ObjectHandle<GameObject>& canvasObject, const ComponentHandle<CoroutineDemoComponent>& demo)
	{
		auto backRowY = -CONTENT_INSET;
		auto runRowY = backRowY - SECONDARY_BUTTON_HEIGHT - ITEM_SPACING;

		auto runButton = UIFactory::CreateButton(canvasObject, "Run all", { -CONTENT_INSET, runRowY },
			{ CONTENT_WIDTH, PRIMARY_BUTTON_HEIGHT }, UIAnchor::BOTTOM_RIGHT)->GetButton();
		runButton->AddClass("primary");
		runButton->OnClick.AddHandle(runButton, [demo]() { demo->StartAll(); });

		auto backButton = UIFactory::CreateButton(canvasObject, "Back", { -CONTENT_INSET, backRowY },
			{ CONTENT_WIDTH, SECONDARY_BUTTON_HEIGHT }, UIAnchor::BOTTOM_RIGHT)->GetButton();
		backButton->AddClass("secondary");
		backButton->OnClick.AddHandle(backButton, []() { SceneManager::LoadScene<ExampleScene>(); });

		SceneSetup::AddMenuNavigation(canvasObject, runButton);
	}
}


namespace DF2D::Core
{
	class CoroutineScheduler;
	class ITimeProvider;
}


namespace CoroutineSidebarBuilder
{
	void Build(
		const ObjectHandle<GameObject>& canvasObject,
		float height,
		CoroutineScheduler* scheduler,
		ITimeProvider* frameTimer,
		const ComponentHandle<CoroutineDemoComponent>& demo)
	{
		// Leaves room for the buttons below
		auto sidebar = SidebarBuilder::CreateSidebar(canvasObject, height, LayoutPadding
		{
			.left = SIDEBAR_PADDING,
			.right = SIDEBAR_PADDING,
			.top = SIDEBAR_PADDING,
			.bottom = SIDEBAR_PADDING + BUTTON_BLOCK_HEIGHT + BUTTON_BLOCK_GAP
		});

		SidebarBuilder::CreateHeader(sidebar, "Coroutines",
			"A coroutine is a function that can wait. Write the steps in order, "
			"co_await a delay, and the scheduler picks the function up again when the wait is over. "
			"Start them together, cancel one, or have one wait for another.");

		CreateControls(sidebar, frameTimer);
		CreateStats(sidebar, scheduler, frameTimer);
		CreateActionButtons(canvasObject, demo);
	}
}