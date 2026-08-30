#include <Engine/ECS/System/Scene/SceneManager.h>
#include "Scenes/ExampleScene.h"
#include "Scenes/ParticleShowcaseScene.h"
#include <array>
#include <cmath>
#include <Constants/CommonColors.h>
#include <Core/Context/Systems/Rendering/Renderer.h>
#include <Core/Math/Vector2.h>
#include <Data/Components/Particles/ParticlePresets.h>
#include <Engine/Blueprints/UI/ButtonBlueprint.h>
#include <Engine/ECS/Component/Particles/ParticleEmitter.h>
#include <Engine/ECS/Component/Rendering/Camera/Camera.h>
#include <Engine/ECS/Component/Transform.h>
#include <Engine/ECS/Component/UI/Button.h>
#include <Engine/ECS/Component/UI/Canvas.h>
#include <Engine/ECS/Component/UI/TextMesh.h>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Data;
using namespace DF2D::Constants;


namespace
{
	// Soft round dot generated for this showcase; see App/Assets/Particles/dot.png.
	constexpr std::string_view PARTICLE_TEXTURE = "App/Assets/Particles/dot.png";


	// sizeScale controls how big each particle sprite is (pure visibility).
	ParticleEmitterProperties ScaledUp(ParticleEmitterProperties properties, float sizeScale, float spreadScale)
	{
		properties.startSizeMin *= sizeScale;
		properties.startSizeMax *= sizeScale;

		properties.shapeSize *= spreadScale;

		properties.startSpeedMin *= spreadScale;
		properties.startSpeedMax *= spreadScale;

		properties.gravity *= spreadScale;

		// More area to cover needs more particles to keep the same density.
		properties.maxParticles = static_cast<int>(properties.maxParticles * spreadScale);
		properties.emissionRate *= spreadScale;

		// Burst particles all land within the spawn area at once, so their brightness stacks
		// immediately (additive blending clips to solid white past a point) instead of fading
		// in and thinning out over time like a continuous emitter's. Scaling burst count by the
		// full factor saturates the shape into a flat blob; the spawn area only grew linearly
		// with spreadScale, so scale the count by the same amount, not by spreadScale^2 worth
		// of area.
		properties.burstCount = static_cast<int>(properties.burstCount * std::sqrt(spreadScale));

		return properties;
	}
}


ObjectHandle<ButtonBlueprint> ParticleShowcaseScene::CreateButton(const std::string& text, const std::function<void()>& onPressedHandler, const std::function<void()>& onEnterHandler)
{
	ButtonBlueprintModel buttonConfiguration =
	{
		ButtonComponentModel
		{
			.buttonSize = Vector2F{ 220.0f, 70.0f }
		},
		TextMeshComponentModel
		{
			.text = text,
			.textColor = CommonColors::YELLOW,
			.fontSize = 90,
			.textObjectInitialScale = Vector2F(0.3f, 0.22f),
			.isCentered = true
		}
	};

	auto buttonObj = GameObject::Instantiate<ButtonBlueprint>(buttonConfiguration);

	auto button = buttonObj->GetComponent<Button>();
	button->AddPressedCallback(button, onPressedHandler);
	button->AddEnterCallback(button, onEnterHandler);

	return buttonObj;
}

ObjectHandle<GameObject> ParticleShowcaseScene::CreateText(const std::string& text, unsigned int fontSize, const Vector2F& scale)
{
	auto textMeshObject = GameObject::Instantiate<GameObject>();

	textMeshObject->AddComponent<TextMesh>(TextMeshComponentModel
		{
			.text = text,
			.textColor = CommonColors::ORANGE,
			.fontSize = fontSize,
			.textObjectInitialScale = scale,
			.isCentered = true
		});

	return textMeshObject;
}

void ParticleShowcaseScene::Enter()
{
	auto renderTargetSize = SceneManager::GetCoreContext().renderer->GetResolutionTarget();

	// Camera (without nothing will render!)
	auto cameraObj = GameObject::Instantiate<GameObject>();
	cameraObj->AddComponent<Camera>();

	// Canvas
	auto canvasObject = GameObject::Instantiate<GameObject>();
	canvasObject->AddComponent<Canvas>();

	// Title
	auto title = CreateText("Particle Emitter Showcase", 100, Vector2F(0.35f, 0.35f));
	title->SetParent(canvasObject);
	title->GetTransform()->SetWorldPosition({ renderTargetSize.x * 0.5f, renderTargetSize.y * 0.1f });

	// One emitter per built-in preset, laid out left to right.
	const std::array<std::pair<std::string, ParticleEmitterProperties>, 5> presets =
	{
		{
			// Fire/Smoke/Dust are slow and stay put, so they can take the full scale-up. Sparks
			// and Explosion are fast one-shot bursts that would otherwise fly clear across the
			// neighbouring columns, so their spread is scaled up far more conservatively.
			{ "Fire", ScaledUp(ParticlePresets::Fire(PARTICLE_TEXTURE), 10.0f, 13.0f) },
			{ "Smoke", ScaledUp(ParticlePresets::Smoke(PARTICLE_TEXTURE), 10.0f, 10.0f) },
			{ "Sparks", ScaledUp(ParticlePresets::Sparks(PARTICLE_TEXTURE), 10.0f, 2.0f) },
			{ "Explosion", ScaledUp(ParticlePresets::Explosion(PARTICLE_TEXTURE), 10.0f, 2.0f) },
			{ "Dust", ScaledUp(ParticlePresets::Dust(PARTICLE_TEXTURE), 10.0f, 10.0f) }
		}
	};

	std::vector<ComponentHandle<ParticleEmitter>> emitters;

	// The world camera is centred on its transform (screen = world + resolution * 0.5),
	// while the canvas is screen-space, so emitter positions need the offset subtracted.
	auto cameraOrigin = Vector2F(static_cast<float>(renderTargetSize.x), static_cast<float>(renderTargetSize.y)) * 0.5f;

	for (size_t i = 0; i < presets.size(); ++i)
	{
		const auto& [name, properties] = presets[i];

		auto screenX = renderTargetSize.x * (0.1f + static_cast<float>(i) * 0.2f);
		auto screenY = renderTargetSize.y * 0.65f;

		auto emitterObj = GameObject::Instantiate<GameObject>();
		emitterObj->GetTransform()->SetWorldPosition({ screenX - cameraOrigin.x, screenY - cameraOrigin.y });
		emitters.push_back(emitterObj->AddComponent<ParticleEmitter>(properties));

		auto label = CreateText(name, 70, Vector2F(0.22f, 0.22f));
		label->SetParent(canvasObject);
		label->GetTransform()->SetWorldPosition({ screenX, renderTargetSize.y * 0.75f });
	}

	// Sparks and Explosion are one-shot bursts; let the player fire them again on demand.
	auto replayButton = CreateButton("Replay Bursts", [emitters]()
		{
			for (const auto& emitter : emitters)
			{
				emitter->Play();
			}
		},
		[]() {});

	replayButton->SetParent(canvasObject);
	replayButton->GetTransform()->SetWorldPosition({ renderTargetSize.x * 0.35f, renderTargetSize.y * 0.9f });

	auto backButton = CreateButton("Back", []() { SceneManager::LoadScene<ExampleScene>(); }, []() {});
	backButton->SetParent(canvasObject);
	backButton->GetTransform()->SetWorldPosition({ renderTargetSize.x * 0.65f, renderTargetSize.y * 0.9f });

	replayButton->GetComponent<Button>()->SetNavigableRightElement(backButton->GetComponent<Button>());
	backButton->GetComponent<Button>()->SetNavigableLeftElement(replayButton->GetComponent<Button>());
}