#include "Blueprints/ExampleBlueprint.h"
#include "Constants/Paths/AppPaths.h"
#include "Scenes/BlueprintShowcaseScene.h"
#include "Scenes/ExampleScene.h"
#include <Core/Math/Vector2.h>
#include <Data/Components/UI/Layout/UIAnchor.h>
#include <Engine/Blueprints/UI/ButtonBlueprint.h>
#include <Engine/Blueprints/UI/TextBlueprint.h>
#include <Engine/ECS/Component/Input/PlayerInput.h>
#include <Engine/ECS/Component/Rendering/Camera/Camera.h>
#include <Engine/ECS/Component/UI/Canvas.h>
#include <Engine/ECS/Component/UI/UINavigator.h>
#include <Engine/ECS/System/Scene/SceneManager.h>
#include <array>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Data;
using namespace DF2D::Constants;


void BlueprintShowcaseScene::Enter()
{
	// Camera (without one, nothing will render!)
	auto cameraObj = GameObject::Instantiate<GameObject>();
	cameraObj->AddComponent<Camera>();

	// Canvas
	auto canvasObject = GameObject::Instantiate<GameObject>();
	auto canvas = canvasObject->AddComponent<Canvas>();
	canvas->LoadStyleSheet(std::string(Constants::Paths::Files::THEME_STYLESHEET));
	canvas->LoadStyleSheet(std::string(Constants::Paths::Files::EXAMPLE_STYLESHEET));

	auto title = GameObject::Instantiate<TextBlueprint>("Blueprints", 44.0f, Vector2F(0.5f, 0.12f), 500.0f);
	title->SetParent(canvasObject);

	auto subtitle = GameObject::Instantiate<TextBlueprint>(
		"A blueprint bundles components into a reusable, prefab-like GameObject type.",
		20.0f,
		Vector2F(0.5f, 0.22f),
		720.0f);
	subtitle->SetParent(canvasObject);

	// Three instances of the same blueprint, spread across the world, each bobbing and spinning on
	// its own: instantiating a blueprint is one call regardless of how many components it bundles.
	constexpr std::array<float, 3> offsetsX = { -260.0f, 0.0f, 260.0f };

	for (auto offsetX : offsetsX)
		GameObject::Instantiate<ExampleBlueprint>(Vector2F(offsetX, 0.0f));

	auto backButtonObj = GameObject::Instantiate<ButtonBlueprint>("Back", UIAnchor::BOTTOM_CENTER, Vector2F(0.0f, -40.0f));
	backButtonObj->SetParent(canvasObject);

	auto backButton = backButtonObj->GetButton();
	backButton->OnClick.AddHandle(backButton, []() { SceneManager::LoadScene<ExampleScene>(); });

	// A controller needs a navigator to reach the UI at all; the keyboard already gets there on its own.
	canvasObject->AddComponent<PlayerInput>("Player1");

	auto navigator = canvasObject->AddComponent<UINavigator>();
	navigator->SetFirstSelected(backButton);
}
