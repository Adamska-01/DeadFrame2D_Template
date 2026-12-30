#include "Builders/Menu/MenuPageBuilder.h"
#include "Constants/Paths/AppPaths.h"
#include "Constants/UI/MenuLayout.h"
#include "Scenes/ExampleScene.h"
#include "Scenes/SettingsScene.h"
#include "Showcases/BlueprintsShowcase.h"
#include "Showcases/CoroutinesShowcase.h"
#include "Showcases/InputShowcase.h"
#include "Showcases/ParticlesShowcase.h"
#include "Showcases/PhysicsShowcase.h"
#include "Showcases/UIShowcase.h"
#include "Utilities/Scene/SceneSetup.h"
#include "Utilities/Settings/PlayerSettingsIO.h"
#include "Utilities/UI/UIFactory.h"
#include <cassert>
#include <cmath>
#include <Core/Context/Systems/Physics/PhysicsEngine2D.h>
#include <Core/Services/Events/EventManager.h>
#include <Data/Systems/UI/UIPseudoClass.h>
#include <Engine/ECS/System/Scene/SceneManager.h>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Data;
using namespace Constants::MenuLayout;


namespace
{
	constexpr float ROW_HEIGHT = 52.0f;

	constexpr float ROW_GAP = 8.0f;

	constexpr float BUTTON_HEIGHT = 56.0f;

	constexpr float BUTTON_GAP = 8.0f;

	constexpr float CONTENT_HEIGHT = PREVIEW_HEIGHT + DETAILS_HEIGHT;

	/** @brief Most rows that fit above Settings and Quit. More would need scrolling. */
	constexpr size_t MAX_ROWS = 10;
}


void ExampleScene::CreateShowcases()
{
	showcases.push_back(ParticlesShowcase::Create());
	showcases.push_back(BlueprintsShowcase::Create());
	showcases.push_back(PhysicsShowcase::Create());
	showcases.push_back(InputShowcase::Create());
	showcases.push_back(CoroutinesShowcase::Create());
	showcases.push_back(UIShowcase::Create());

	assert(showcases.size() <= MAX_ROWS);
}

void ExampleScene::ResetEngineState()
{
	auto coreContext = SceneManager::GetCoreContext();

	PlayerSettingsIO::Apply(coreContext, PlayerSettingsIO::Load());

	if (auto* physicsEngine = coreContext.physicsEngine; physicsEngine != nullptr)
	{
		// Physics settings carry over between scenes, and the Physics showcase changes them
		static const auto defaultGravity = physicsEngine->GetGravity();

		physicsEngine->SetGravity(defaultGravity);
		physicsEngine->SetDebugDrawEnabled(false);
	}
}

void ExampleScene::CreateMenu(const ObjectHandle<GameObject>& canvasObject, const Vector2F& topLeft)
{
	for (size_t i = 0; i < showcases.size(); ++i)
	{
		auto row = UIFactory::CreateButton(canvasObject, showcases[i].name,
			{ topLeft.x, topLeft.y + (ROW_HEIGHT + ROW_GAP) * i }, { LIST_WIDTH, ROW_HEIGHT })->GetButton();
		row->GetGameObject()->GetComponent<RectTransform>()->AddClass("showcase-row");
		row->OnClick.AddHandle(row, showcases[i].open);

		rows.push_back(row);
	}

	auto buttonSize = Vector2F((LIST_WIDTH - BUTTON_GAP) * 0.5f, BUTTON_HEIGHT);
	auto buttonTop = topLeft.y + CONTENT_HEIGHT - BUTTON_HEIGHT;

	auto settingsButton = UIFactory::CreateButton(canvasObject, "Settings", { topLeft.x, buttonTop }, buttonSize)
		->GetButton();
	settingsButton->OnClick.AddHandle(settingsButton, []() { SceneManager::LoadScene<SettingsScene>(); });

	auto quitButton = UIFactory::CreateButton(canvasObject, "Quit",
		{ topLeft.x + buttonSize.x + BUTTON_GAP, buttonTop }, buttonSize)->GetButton();
	quitButton->OnClick.AddHandle(quitButton, []() { SceneManager::GetServiceContext().eventManager->RequestQuit(); });
}

void ExampleScene::Select(int index)
{
	if (index == selected)
		return;

	selected = index;

	for (size_t i = 0; i < rows.size(); ++i)
	{
		rows[i]->SetClass("selected", static_cast<int>(i) == selected);
	}

	const auto& showcase = showcases[static_cast<size_t>(selected)];

	details.title->SetText(showcase.name);
	details.description->SetText(showcase.description);
	details.placeholder->SetText(showcase.preview ? "" : "No preview yet");

	// Release handles before destroying the objects
	previewUpdate = {};

	if (previewRoot != nullptr)
	{
		previewRoot->Destroy();
	}

	previewRoot = GameObject::Instantiate<GameObject>();

	auto window = SceneSetup::CreateObject(
		{ previewArea.left + previewArea.width * 0.5f, previewArea.top + previewArea.height * 0.5f },
		previewRoot);

	SceneSetup::AddSprite(window, showcase.windowTexture,
		{ static_cast<int>(previewArea.width), static_cast<int>(previewArea.height) }, -8);

	if (showcase.preview)
	{
		previewUpdate = showcase.preview(previewRoot, previewArea);
	}
}

void ExampleScene::UpdateSelection()
{
	auto hovered = -1;
	auto focused = -1;

	for (size_t i = 0; i < rows.size(); ++i)
	{
		if (rows[i]->HasState(UIPseudoClass::HOVER))
		{
			hovered = static_cast<int>(i);
		}

		if (rows[i]->HasState(UIPseudoClass::FOCUS))
		{
			focused = static_cast<int>(i);
		}
	}

	// Keep the preview when focus moves to Settings or Quit
	auto wanted = selected < 0 && !rows.empty() ? 0 : selected;

	if (focused != lastFocused && focused >= 0)
	{
		wanted = focused;
	}

	if (hovered != lastHovered && hovered >= 0)
	{
		wanted = hovered;
	}

	lastHovered = hovered;
	lastFocused = focused;

	if (wanted >= 0)
	{
		Select(wanted);
	}
}

void ExampleScene::Enter()
{
	ResetEngineState();

	SceneSetup::CreateCamera();

	auto canvas = SceneSetup::CreateCanvas(Constants::Paths::Files::MENU_STYLESHEET);
	auto canvasObject = canvas->GetGameObject();
	auto uiScale = SceneSetup::GetCanvasScale(canvas);
	auto targetSize = SceneSetup::GetTargetSize();
	auto canvasSize = targetSize * (1.0f / uiScale);

	auto topLeft = Vector2F(
		(canvasSize.x - LIST_WIDTH - COLUMN_GAP - PREVIEW_WIDTH) * 0.5f,
		(canvasSize.y - PAGE_HEIGHT) * 0.5f + CONTENT_TOP);

	// The preview is drawn in the world, so use world coordinates
	previewArea = PreviewArea
	{
		.left = std::round((topLeft.x + LIST_WIDTH + COLUMN_GAP) * uiScale - targetSize.x * 0.5f),
		.top = std::round(topLeft.y * uiScale - targetSize.y * 0.5f),
		.width = std::round(PREVIEW_WIDTH * uiScale),
		.height = std::round(PREVIEW_HEIGHT * uiScale)
	};

	CreateShowcases();

	MenuPageBuilder::CreateBackdrop(targetSize);
	MenuPageBuilder::PaintWindows(showcases,
		{ static_cast<int>(previewArea.width), static_cast<int>(previewArea.height) });
	MenuPageBuilder::CreateAmbience(targetSize);
	MenuPageBuilder::CreateHeader(canvasObject, canvasSize);
	details = MenuPageBuilder::CreateDetails(canvasObject, canvasSize);

	CreateMenu(canvasObject, topLeft);

	SceneSetup::AddMenuNavigation(canvasObject, rows.empty() ? ComponentHandle<Button>() : rows.front());
}

void ExampleScene::Update(float deltaTime)
{
	Scene::Update(deltaTime);

	// Asked again here, as the navigator's own request can be lost while the UI is still being built
	if (selected < 0 && !rows.empty())
	{
		rows.front()->Focus();
	}

	UpdateSelection();

	if (previewUpdate)
	{
		previewUpdate(deltaTime);
	}
}