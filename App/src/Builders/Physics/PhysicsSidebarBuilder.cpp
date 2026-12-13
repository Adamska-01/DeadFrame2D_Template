#include "Builders/Physics/PhysicsSidebarBuilder.h"
#include "Builders/Sidebar/SidebarBuilder.h"
#include "Components/Physics/PhysicsStatsComponent.h"
#include "Constants/UI/Palette.h"
#include "Constants/UI/SidebarLayout.h"
#include "Scenes/ExampleScene.h"
#include "Utilities/Scene/SceneSetup.h"
#include "Utilities/UI/UIFactory.h"
#include <Core/Context/Systems/Physics/PhysicsEngine2D.h>
#include <Engine/ECS/Component/UI/Layout/HorizontalLayoutGroup.h>
#include <Engine/ECS/Component/UI/Layout/LayoutElement.h>
#include <Engine/ECS/Component/UI/Layout/VerticalLayoutGroup.h>
#include <Engine/ECS/Component/UI/ScrollView.h>
#include <Engine/ECS/System/Scene/SceneManager.h>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Data;
using namespace Constants::Palette;
using namespace Constants::SidebarLayout;


namespace
{
	/** @brief Fits "Ghost layer", the longest label. */
	constexpr float LABEL_WIDTH = 112.0f;

	constexpr int STAT_COUNT = 2;

	constexpr float STAT_HEIGHT = 50.0f;

	constexpr float STAT_WIDTH = (CONTENT_WIDTH - ROW_GAP * (STAT_COUNT - 1)) / STAT_COUNT;

	// Drop is the main action, so it gets a full row
	constexpr float PRIMARY_BUTTON_HEIGHT = 60.0f;

	constexpr float SECONDARY_BUTTON_HEIGHT = 52.0f;

	constexpr float SECONDARY_BUTTON_WIDTH = (CONTENT_WIDTH - ITEM_SPACING) * 0.5f;

	constexpr float BUTTON_BLOCK_HEIGHT = PRIMARY_BUTTON_HEIGHT + ITEM_SPACING + SECONDARY_BUTTON_HEIGHT;

	/** @brief The same gap as above the first heading. */
	constexpr float BUTTON_BLOCK_GAP = ITEM_SPACING + SECTION_SPACER + ITEM_SPACING;

	/** @brief Scrollbar space: a 12dp gap plus the 10dp bar. */
	constexpr float SCROLLBAR_GUTTER = 22.0f;


	/** @brief Holds everything below the header, and scrolls when it gets too tall. */
	ObjectHandle<GameObject> CreateControlList(const ObjectHandle<GameObject>& sidebar)
	{
		auto list = GameObject::Instantiate<GameObject>();
		list->SetParent(sidebar);
		list->AddComponent<RectTransform>();

		// Fills the remaining height. The extra width keeps the scrollbar out of the rows.
		auto sizing = list->AddComponent<LayoutElement>();
		sizing->SetPreferredSize(Vector2F(CONTENT_WIDTH + SCROLLBAR_GUTTER, 0.0f));
		sizing->SetFlexGrow(1.0f);

		list->AddComponent<ScrollView>();
		list->AddComponent<VerticalLayoutGroup>()->SetSpacing(ITEM_SPACING);

		return list;
	}

	void CreateControls(
		const ObjectHandle<GameObject>& list,
		PhysicsEngine2D* physicsEngine,
		const ComponentHandle<BodyDropperComponent>& dropper)
	{
		// Only affects new bodies, as a shape is fixed once created
		SidebarBuilder::CreateSection(list, "Applied On Next drop");

		SidebarBuilder::CreateDropdownRow(list, "Shape", LABEL_WIDTH, { "Box", "Ball", "Mixed" },
			static_cast<int>(SpawnShape::MIXED),
			[dropper](int index) { dropper->SetSpawnShape(static_cast<SpawnShape>(index)); });

		SidebarBuilder::CreateSection(list, "Applied To World");

		// A percentage of the default in PhysicsConfig.json
		auto baseGravityY = physicsEngine != nullptr ? physicsEngine->GetGravity().y : 0.0f;

		SidebarBuilder::CreateSliderRow(list, "Gravity", LABEL_WIDTH, 0.0f, 250.0f, 100.0f, "%",
			[physicsEngine, baseGravityY](float value)
			{
				if (physicsEngine == nullptr)
					return;

				physicsEngine->SetGravity(Vector2F(0.0f, baseGravityY * value / 100.0f));
			});

		SidebarBuilder::CreateSliderRow(list, "Bounciness", LABEL_WIDTH, 0.0f, 95.0f, 20.0f, "%",
			[dropper](float value) { dropper->SetBounciness(value / 100.0f); });

		SidebarBuilder::CreateSliderRow(list, "Friction", LABEL_WIDTH, 0.0f, 100.0f, 30.0f, "%",
			[dropper](float value) { dropper->SetFriction(value / 100.0f); });

		// Turning ghosts off separates overlapping bodies, so the pile jumps
		SidebarBuilder::CreateToggleRow(list, "Ghost layer", LABEL_WIDTH, false,
			[dropper](bool isOn) { dropper->SetGhostLayer(isOn); });

		SidebarBuilder::CreateToggleRow(list, "Outlines", LABEL_WIDTH, false,
			[physicsEngine](bool isOn)
			{
				if (physicsEngine == nullptr)
					return;

				physicsEngine->SetDebugDrawEnabled(isOn);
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

	/** @brief Fixed below the list, so always visible. */
	void CreateStats(
		const ObjectHandle<GameObject>& sidebar,
		PhysicsEngine2D* physicsEngine,
		const ComponentHandle<BodyDropperComponent>& dropper)
	{
		SidebarBuilder::CreateSection(sidebar, "Live");

		auto statRow = UIFactory::CreateElement(sidebar, { CONTENT_WIDTH, STAT_HEIGHT });
		statRow->AddComponent<HorizontalLayoutGroup>()->SetSpacing(ROW_GAP);

		auto bodiesText = CreateStat(statRow, "Bodies");
		auto gravityText = CreateStat(statRow, "Gravity");

		sidebar->AddComponent<PhysicsStatsComponent>(dropper, physicsEngine, bodiesText, gravityText);
	}

	// Parented to the canvas so they stay at the bottom of the sidebar
	void CreateActionButtons(
		const ObjectHandle<GameObject>& canvasObject,
		const ComponentHandle<BodyDropperComponent>& dropper,
		const ComponentHandle<BoostPadComponent>& boostPad)
	{
		auto secondaryRowY = -CONTENT_INSET;
		auto primaryRowY = secondaryRowY - SECONDARY_BUTTON_HEIGHT - ITEM_SPACING;

		auto dropButton = UIFactory::CreateButton(canvasObject, "Drop", { -CONTENT_INSET, primaryRowY },
			{ CONTENT_WIDTH, PRIMARY_BUTTON_HEIGHT }, UIAnchor::BOTTOM_RIGHT)->GetButton();
		dropButton->AddClass("primary");
		dropButton->OnClick.AddHandle(dropButton, [dropper]() { dropper->Drop(); });

		auto clearButton = UIFactory::CreateButton(canvasObject, "Clear",
			{ -CONTENT_INSET - SECONDARY_BUTTON_WIDTH - ITEM_SPACING, secondaryRowY },
			{ SECONDARY_BUTTON_WIDTH, SECONDARY_BUTTON_HEIGHT }, UIAnchor::BOTTOM_RIGHT)->GetButton();
		clearButton->AddClass("secondary");
		clearButton->OnClick.AddHandle(clearButton, [dropper, boostPad]()
		{
			dropper->Clear();
			boostPad->Clear();
		});

		auto backButton = UIFactory::CreateButton(canvasObject, "Back", { -CONTENT_INSET, secondaryRowY },
			{ SECONDARY_BUTTON_WIDTH, SECONDARY_BUTTON_HEIGHT }, UIAnchor::BOTTOM_RIGHT)->GetButton();
		backButton->AddClass("secondary");
		backButton->OnClick.AddHandle(backButton, []() { SceneManager::LoadScene<ExampleScene>(); });

		SceneSetup::AddMenuNavigation(canvasObject, dropButton);
	}
}


namespace PhysicsSidebarBuilder
{
	void Build(
		const ObjectHandle<GameObject>& canvasObject,
		float height,
		PhysicsEngine2D* physicsEngine,
		const ComponentHandle<BodyDropperComponent>& dropper,
		const ComponentHandle<BoostPadComponent>& boostPad)
	{
		// Leaves room for the buttons below the list
		auto sidebar = SidebarBuilder::CreateSidebar(canvasObject, height, LayoutPadding
		{
			.left = SIDEBAR_PADDING,
			.right = SIDEBAR_PADDING,
			.top = SIDEBAR_PADDING,
			.bottom = SIDEBAR_PADDING + BUTTON_BLOCK_HEIGHT + BUTTON_BLOCK_GAP
		});

		SidebarBuilder::CreateHeader(sidebar, "Physics",
			"Bodies and colliders simulated by Box2D. "
			"Drop objects into the scene and watch them bounce, slide, and "
			"interact with the platforms. Touch the launch pad to send them "
			"flying back into the air.");

		CreateControls(CreateControlList(sidebar), physicsEngine, dropper);
		CreateStats(sidebar, physicsEngine, dropper);
		CreateActionButtons(canvasObject, dropper, boostPad);
	}
}