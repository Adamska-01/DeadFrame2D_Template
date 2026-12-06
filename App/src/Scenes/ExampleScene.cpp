#include "Constants/Paths/AppPaths.h"
#include "Data/PlayerSettingsIO.h"
#include "Scenes/BlueprintShowcaseScene.h"
#include "Scenes/ExampleScene.h"
#include "Scenes/ParticleShowcaseScene.h"
#include "Scenes/PhysicsShowcaseScene.h"
#include "Scenes/SettingsScene.h"
#include <Constants/CommonColors.h>
#include <Constants/Paths/ResourcePaths.h>
#include <Core/Context/Systems/Graphics/TextureManager.h>
#include <Core/Math/Vector2.h>
#include <Core/Services/Events/EventManager.h>
#include <Data/Components/UI/Layout/UIAnchor.h>
#include <Engine/Blueprints/UI/TextBlueprint.h>
#include <Engine/ECS/Component/Input/PlayerInput.h>
#include <Engine/ECS/Component/Rendering/Camera/Camera.h>
#include <Engine/ECS/Component/UI/Button.h>
#include <Engine/ECS/Component/UI/Canvas.h>
#include <Engine/ECS/Component/UI/Image.h>
#include <Engine/ECS/Component/UI/Layout/GridLayoutGroup.h>
#include <Engine/ECS/Component/UI/RectTransform.h>
#include <Engine/ECS/Component/UI/Text.h>
#include <Engine/ECS/Component/UI/UINavigator.h>
#include <Engine/ECS/System/Scene/SceneManager.h>
#include <string>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Data;
using namespace DF2D::Constants;


ObjectHandle<GameObject> ExampleScene::CreateMenuButton(const ObjectHandle<GameObject>& parent, const std::string& text)
{
	auto buttonObject = GameObject::Instantiate<GameObject>();
	buttonObject->SetParent(parent);
	buttonObject->AddComponent<RectTransform>()->SetSizeDelta({ 320.0f, 56.0f });
	buttonObject->AddComponent<Button>()->SetText(text);

	return buttonObject;
}

void ExampleScene::Enter()
{
	PlayerSettingsIO::Apply(SceneManager::GetCoreContext(), PlayerSettingsIO::Load());

	// Camera (without one, nothing will render!)
	auto cameraObj = GameObject::Instantiate<GameObject>();
	cameraObj->AddComponent<Camera>();

	// Canvas: the root of the UI tree.
	auto canvasObject = GameObject::Instantiate<GameObject>();
	auto canvas = canvasObject->AddComponent<Canvas>();
	canvas->LoadStyleSheet(std::string(Constants::Paths::Files::THEME_STYLESHEET));
	canvas->LoadStyleSheet(std::string(Constants::Paths::Files::EXAMPLE_STYLESHEET));

	// Size the title from the texture's aspect ratio to avoid stretching if the source image changes.
	const auto& TITLE_SPRITE_PATH = Paths::Files::SPLASH_SCREEN;
	constexpr float TITLE_WIDTH = 480.0f;
	constexpr float TITLE_TOP_OFFSET = 20.0f;

	auto* textureManager = SceneManager::GetCoreContext().textureManager;
	auto titleTextureSize = textureManager->GetTextureSize(textureManager->LoadTexture(TITLE_SPRITE_PATH));

	// Falls back to 16:9 if the texture failed to load, so a missing file shrinks the title to nothing
	// rather than dividing by zero.
	auto titleHeight = titleTextureSize.x > 0
		? TITLE_WIDTH * static_cast<float>(titleTextureSize.y) / static_cast<float>(titleTextureSize.x)
		: TITLE_WIDTH * (9.0f / 16.0f);

	auto titleObject = GameObject::Instantiate<GameObject>();
	titleObject->SetParent(canvasObject);

	auto titleRect = titleObject->AddComponent<RectTransform>();
	titleRect->SetAnchorPreset(UIAnchor::TOP_CENTER);
	titleRect->SetAnchoredPosition(Vector2F(0.0f, TITLE_TOP_OFFSET));
	titleRect->SetSizeDelta(Vector2F(TITLE_WIDTH, titleHeight));

	titleObject->AddComponent<Image>()->SetSprite(TITLE_SPRITE_PATH);

	auto subtitle = GameObject::Instantiate<TextBlueprint>(
		"Pick a scene to see what the engine can do.",
		20.0f,
		CommonColors::WHITE,
		UIAnchor::TOP_CENTER,
		Vector2F(0.0f, TITLE_TOP_OFFSET + titleHeight + 16.0f),
		Vector2F(640.0f, 32.0f));
	subtitle->SetParent(canvasObject);

	// The menu uses a 2-column grid of buttons.
	// The container is sized to fit exactly two buttons plus their spacing.
	const auto MENU_BUTTON_SIZE = Vector2F(320.0f, 56.0f);
	constexpr auto MENU_SPACING = 16.0f;
	constexpr auto MENU_COLUMNS = 2;
	constexpr auto MENU_ROWS = 3;
	constexpr auto WRAP_SLACK = 2.0f;

	auto menuObject = GameObject::Instantiate<GameObject>();
	menuObject->SetParent(canvasObject);

	auto menuRect = menuObject->AddComponent<RectTransform>();
	menuRect->SetAnchorPreset(UIAnchor::CENTER);
	menuRect->SetAnchoredPosition(Vector2F(0.0f, 20.0f));
	menuRect->SetSizeDelta(Vector2F(
		MENU_BUTTON_SIZE.x * MENU_COLUMNS + MENU_SPACING * (MENU_COLUMNS - 1) + WRAP_SLACK,
		MENU_BUTTON_SIZE.y * MENU_ROWS + MENU_SPACING * (MENU_ROWS - 1)));

	menuObject->AddComponent<GridLayoutGroup>()->SetSpacing(MENU_SPACING);

	auto particlesButton = CreateMenuButton(menuObject, "Particles");
	particlesButton->GetComponent<Button>()->OnClick.AddHandle(
		particlesButton->GetComponent<Button>(),
		[]() { SceneManager::LoadScene<ParticleShowcaseScene>(); });

	auto blueprintsButton = CreateMenuButton(menuObject, "Blueprints");
	blueprintsButton->GetComponent<Button>()->OnClick.AddHandle(
		blueprintsButton->GetComponent<Button>(),
		[]() { SceneManager::LoadScene<BlueprintShowcaseScene>(); });

	auto physicsButton = CreateMenuButton(menuObject, "Physics");
	physicsButton->GetComponent<Button>()->OnClick.AddHandle(
		physicsButton->GetComponent<Button>(),
		[]() { SceneManager::LoadScene<PhysicsShowcaseScene>(); });

	auto settingsButton = CreateMenuButton(menuObject, "Settings");
	settingsButton->GetComponent<Button>()->OnClick.AddHandle(
		settingsButton->GetComponent<Button>(),
		[]() { SceneManager::LoadScene<SettingsScene>(); });

	auto quitButton = CreateMenuButton(menuObject, "Quit");
	quitButton->GetComponent<Button>()->OnClick.AddHandle(
		quitButton->GetComponent<Button>(),
		[]() { SceneManager::GetServiceContext().eventManager->RequestQuit(); });

	// Add input and navigation so the UI can be controlled with a keyboard or controller.
	canvasObject->AddComponent<PlayerInput>("Player1");

	auto navigator = canvasObject->AddComponent<UINavigator>();
	navigator->SetFirstSelected(particlesButton->GetComponent<Button>());
}