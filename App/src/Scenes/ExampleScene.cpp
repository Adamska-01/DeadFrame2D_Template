#include "Blueprints/ExampleBlueprint.h"
#include "Scenes/ExampleScene.h"
#include "Scenes/ParticleShowcaseScene.h"
#include <Constants/CommonColors.h>
#include <Core/Context/Systems/Rendering/Renderer.h>
#include <Core/Math/Vector2.h>
#include <Core/Services/Events/EventManager.h>
#include <Engine/Blueprints/UI/ButtonBlueprint.h>
#include <Engine/ECS/Component/Rendering/Camera/Camera.h>
#include <Engine/ECS/Component/Transform.h>
#include <Engine/ECS/Component/UI/Button.h>
#include <Engine/ECS/Component/UI/Canvas.h>
#include <Engine/ECS/Component/UI/Layout/VerticalLayoutGroup.h>
#include <Engine/ECS/Component/UI/TextMesh.h>
#include <Engine/ECS/System/Scene/SceneManager.h>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Data;
using namespace DF2D::Constants;


ObjectHandle<ButtonBlueprint> ExampleScene::CreateButton(const std::string& text, const std::function<void()>& onPressedHandler, const std::function<void()>& onEnterHandler)
{
	ButtonBlueprintModel buttonConfiguration =
	{
		ButtonComponentModel
		{
			.buttonSize = Vector2F{ 275.0f, 80.0f }
		},
		TextMeshComponentModel
		{
			.text = text,
			.textColor = CommonColors::YELLOW,
			.fontSize = 100,
			.textObjectInitialScale = Vector2F(0.35f, 0.25f),
			.isCentered = true
		}
	};

	auto buttonObj = GameObject::Instantiate<ButtonBlueprint>(buttonConfiguration);

	// Handles registered with the button's own handle expire automatically when the button is destroyed.
	auto button = buttonObj->GetComponent<Button>();
	button->AddPressedCallback(button, onPressedHandler);
	button->AddEnterCallback(button, onEnterHandler);

	return buttonObj;
}

ObjectHandle<GameObject> ExampleScene::CreateText(const std::string& text)
{
	auto textMeshObject = GameObject::Instantiate<GameObject>();

	textMeshObject->AddComponent<TextMesh>(TextMeshComponentModel
		{
			.text = text,
			.textColor = CommonColors::ORANGE,
			.fontSize = 100,
			.textObjectInitialScale = Vector2F(0.4f, 0.4f),
			.isCentered = true
		});

	return textMeshObject;
}

void ExampleScene::Enter()
{
	auto renderTargetSize = SceneManager::GetCoreContext().renderer->GetResolutionTarget();

	// Camera (without nothing will render!)
	auto cameraObj = GameObject::Instantiate<GameObject>();
	cameraObj->AddComponent<Camera>();

	// Canvas
	auto canvasObject = GameObject::Instantiate<GameObject>();
	canvasObject->AddComponent<Canvas>();

	// Text
	auto title = CreateText("Example Scene");
	title->SetParent(canvasObject);
	title->GetTransform()->SetWorldPosition({ renderTargetSize.x * 0.5f, renderTargetSize.y * 0.1f });

	auto layoutTitle = CreateText("UI Example\n ");

	auto gameObjectTitle = CreateText("GameObject Example\n ");
	gameObjectTitle->SetParent(canvasObject);
	gameObjectTitle->GetTransform()->SetWorldPosition({ renderTargetSize.x * 0.7f, renderTargetSize.y * 0.4f });

	// Buttons
	auto continueButton = CreateButton("Click Me!", []() {}, []() {});
	auto particlesButton = CreateButton("Particles", []() { SceneManager::LoadScene<ParticleShowcaseScene>(); }, []() {});
	auto quitButton = CreateButton("Quit", []() { SceneManager::GetServiceContext().eventManager->RequestQuit(); }, []() {});

	// Navigation
	continueButton->GetComponent<Button>()->SetNavigableDownElement(particlesButton->GetComponent<Button>());
	particlesButton->GetComponent<Button>()->SetNavigableUpElement(continueButton->GetComponent<Button>());
	particlesButton->GetComponent<Button>()->SetNavigableDownElement(quitButton->GetComponent<Button>());
	quitButton->GetComponent<Button>()->SetNavigableUpElement(particlesButton->GetComponent<Button>());

	// Layout
	auto layout = GameObject::Instantiate<GameObject>();
	layout->AddComponent<VerticalLayoutGroup>(20.0f, LayoutPadding());
	layout->GetTransform()->SetWorldPosition({ renderTargetSize.x * 0.3f, renderTargetSize.y * 0.5f });

	layoutTitle->SetParent(layout);
	continueButton->SetParent(layout);
	particlesButton->SetParent(layout);
	quitButton->SetParent(layout);

	layout->SetParent(canvasObject);

	// Blueprint
	auto blueprintExample = GameObject::Instantiate<ExampleBlueprint>(Vector2F(renderTargetSize.x * 0.2f, renderTargetSize.y * 0.05f));
}