#include "Constants/Paths/AppPaths.h"
#include "Scenes/ExampleScene.h"
#include "Scenes/ParticleShowcaseScene.h"
#include <array>
#include <cmath>
#include <Constants/CommonColors.h>
#include <Core/Context/Systems/Rendering/Renderer.h>
#include <Core/Math/Vector2.h>
#include <Data/Components/Particles/ParticlePresets.h>
#include <Data/Components/UI/Layout/UIAnchor.h>
#include <Engine/Blueprints/UI/ButtonBlueprint.h>
#include <Engine/Blueprints/UI/TextBlueprint.h>
#include <Engine/ECS/Component/Input/PlayerInput.h>
#include <Engine/ECS/Component/Particles/ParticleEmitter.h>
#include <Engine/ECS/Component/Rendering/Camera/Camera.h>
#include <Engine/ECS/Component/Transform.h>
#include <Engine/ECS/Component/UI/Canvas.h>
#include <Engine/ECS/Component/UI/UINavigator.h>
#include <Engine/ECS/System/Scene/SceneManager.h>
#include <string>
#include <utility>
#include <vector>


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


void ParticleShowcaseScene::BurstAll()
{
	for (auto& emitter : emitters)
	{
		if (!emitter)
			continue;

		emitter->Burst(emitter->GetProperties().burstCount);
	}
}

void ParticleShowcaseScene::Enter()
{
	auto renderTargetSize = SceneManager::GetCoreContext().renderer->GetResolutionTarget();

	// Camera (without one, nothing will render!)
	auto cameraObj = GameObject::Instantiate<GameObject>();
	cameraObj->AddComponent<Camera>();

	// Canvas
	auto canvasObject = GameObject::Instantiate<GameObject>();
	auto canvas = canvasObject->AddComponent<Canvas>();
	canvas->LoadStyleSheet(std::string(Constants::Paths::Files::THEME_STYLESHEET));
	canvas->LoadStyleSheet(std::string(Constants::Paths::Files::EXAMPLE_STYLESHEET));

	auto title = GameObject::Instantiate<TextBlueprint>("Particle Emitter Showcase", 40.0f, Vector2F(0.5f, 0.1f), 640.0f);
	title->SetParent(canvasObject);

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

		auto label = GameObject::Instantiate<TextBlueprint>(name, 28.0f, Vector2F(0.1f + static_cast<float>(i) * 0.2f, 0.78f), 220.0f);
		label->SetParent(canvasObject);
	}

	auto burstButtonObj = GameObject::Instantiate<ButtonBlueprint>("Burst", UIAnchor::BOTTOM_CENTER, Vector2F(-110.0f, -40.0f));
	burstButtonObj->SetParent(canvasObject);

	auto burstButton = burstButtonObj->GetButton();
	burstButton->OnClick.AddHandle(burstButton, [this]() { BurstAll(); });

	auto backButtonObj = GameObject::Instantiate<ButtonBlueprint>("Back", UIAnchor::BOTTOM_CENTER, Vector2F(110.0f, -40.0f));
	backButtonObj->SetParent(canvasObject);

	auto backButton = backButtonObj->GetButton();
	backButton->OnClick.AddHandle(backButton, []() { SceneManager::LoadScene<ExampleScene>(); });

	// A controller needs a navigator to reach the UI at all; the keyboard already gets there on its own.
	canvasObject->AddComponent<PlayerInput>("Player1");

	auto navigator = canvasObject->AddComponent<UINavigator>();
	navigator->SetFirstSelected(burstButton);
}