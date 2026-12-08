#include "Constants/Paths/AppPaths.h"
#include "Scenes/ExampleScene.h"
#include "Scenes/ParticleShowcaseScene.h"
#include <algorithm>
#include <cmath>
#include <Core/Context/Systems/Graphics/TextureManager.h>
#include <Core/Context/Systems/Rendering/Renderer.h>
#include <Core/Math/Color.h>
#include <Core/Math/Vector2.h>
#include <cstdint>
#include <cstdlib>
#include <Data/Components/Particles/ParticlePresets.h>
#include <Data/Components/UI/Layout/UIAnchor.h>
#include <Engine/Blueprints/UI/ButtonBlueprint.h>
#include <Engine/ECS/Component/Input/PlayerInput.h>
#include <Engine/ECS/Component/Rendering/Camera/Camera.h>
#include <Engine/ECS/Component/Rendering/SpriteRenderer.h>
#include <Engine/ECS/Component/Transform.h>
#include <Engine/ECS/Component/UI/Canvas.h>
#include <Engine/ECS/Component/UI/Image.h>
#include <Engine/ECS/Component/UI/Layout/HorizontalLayoutGroup.h>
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


	// --- Page, in canvas units -------------------------------------------------------------------
	constexpr float SCREEN_MARGIN = 40.0f;
	constexpr float DOCK_HEIGHT = 200.0f;
	constexpr float CARD_HEIGHT = 116.0f;
	constexpr float DOCK_GAP = 16.0f;
	constexpr float CARD_GAP = 12.0f;
	constexpr float CAPTION_INSET = 28.0f;

	// --- Lane card -------------------------------------------------------------------------------
	constexpr float CARD_PADDING = 16.0f;
	constexpr float ACTION_WIDTH = 110.0f;
	constexpr float ACTION_HEIGHT = 34.0f;
	constexpr float RAMP_HEIGHT = 6.0f;
	constexpr float METER_HEIGHT = 4.0f;

	// --- Dock ------------------------------------------------------------------------------------
	constexpr float DOCK_PADDING = 32.0f;
	constexpr float INTRO_WIDTH = 360.0f;
	constexpr float COLUMN_GAP = 40.0f;
	constexpr float ACTIONS_WIDTH = 380.0f;
	constexpr float ROW_HEIGHT = 32.0f;
	constexpr float ROW_PITCH = 48.0f;
	constexpr float LABEL_WIDTH = 114.0f;
	constexpr float ROW_GAP = 16.0f;
	// SliderBlueprint hangs its number off the right of the bar: a 12dp gap, then a 56dp column.
	constexpr float SLIDER_VALUE_RESERVE = 68.0f;
	constexpr float SLIDER_HEIGHT = 20.0f;
	constexpr float TOGGLE_SIZE = 22.0f;

	// --- Stage, in render-target pixels ----------------------------------------------------------
	/** @brief How far down the stage the emitters stand: most effects rise, a few spread all ways. */
	constexpr float EMITTER_HEIGHT_FRACTION = 0.76f;
	constexpr int DOT_SPACING = 32;
	constexpr int BRACKET_LENGTH = 36;
	constexpr int BRACKET_THICKNESS = 3;
	constexpr int PAD_HALF_WIDTH = 42;
	constexpr float GLOW_RADIUS_X = 150.0f;
	constexpr float GLOW_RADIUS_Y = 90.0f;
	constexpr float GLOW_STRENGTH = 0.16f;

	/** @brief Seconds between bursts while auto burst is on. */
	constexpr float AUTO_BURST_INTERVAL = 1.4f;

	const Color TEXT_COLOR{ 0xe8, 0xe8, 0xec, 255 };
	const Color LABEL_COLOR{ 0xc8, 0xc8, 0xd0, 255 };
	const Color MUTED_COLOR{ 0x9a, 0x9a, 0xa4, 255 };
	const Color DIM_COLOR{ 0x6a, 0x6a, 0x74, 255 };
	const Color ACCENT_COLOR{ 0xe0, 0xa0, 0x30, 255 };

	const Color STAGE_COLOR{ 0x0b, 0x0b, 0x0e, 255 };
	const Color DOT_COLOR{ 0x26, 0x26, 0x2e, 255 };
	const Color DIVIDER_COLOR{ 0x1e, 0x1e, 0x25, 255 };
	const Color GROUND_COLOR{ 0x2c, 0x2c, 0x35, 255 };
	const Color EDGE_COLOR{ 0x33, 0x33, 0x3d, 255 };
	const Color CARD_COLOR{ 0x16, 0x16, 0x1a, 255 };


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

	/** @brief A one-shot preset only produces particles when asked to. */
	bool IsOneShot(const ParticleEmitterProperties& properties)
	{
		return !properties.loop;
	}

	Color Mix(const Color& from, const Color& to, float amount)
	{
		auto channel = [amount](uint8_t a, uint8_t b)
		{
			return static_cast<uint8_t>(std::lround(a + (b - a) * amount));
		};

		return Color{ channel(from.r, to.r), channel(from.g, to.g), channel(from.b, to.b), 255 };
	}

	void PutPixel(std::vector<uint8_t>& pixels, int width, int x, int y, const Color& color)
	{
		auto offset = static_cast<size_t>(y * width + x) * 4;

		pixels[offset + 0] = color.r;
		pixels[offset + 1] = color.g;
		pixels[offset + 2] = color.b;
		pixels[offset + 3] = color.a;
	}

	/**
	 * @brief The stage: a dot field, a divider between lanes, a ground line, and under each emitter a
	 * pad with a faint glow in that preset's colour. Corner brackets match the other showcases.
	 */
	std::vector<uint8_t> BuildStagePixels(const Vector2I& size, int groundY, const std::vector<Color>& laneColors)
	{
		std::vector<uint8_t> pixels(static_cast<size_t>(size.x) * static_cast<size_t>(size.y) * 4);

		auto laneWidth = static_cast<float>(size.x) / static_cast<float>(laneColors.size());

		for (auto y = 0; y < size.y; ++y)
		{
			for (auto x = 0; x < size.x; ++x)
			{
				auto lane = std::min(static_cast<size_t>(static_cast<float>(x) / laneWidth), laneColors.size() - 1);
				auto fromCenter = static_cast<float>(x) - (static_cast<float>(lane) + 0.5f) * laneWidth;
				auto fromGround = static_cast<float>(y - groundY);

				auto isDot = x % DOT_SPACING < 2 && y % DOT_SPACING < 2;
				auto color = isDot ? DOT_COLOR : STAGE_COLOR;

				// Lane borders, dashed
				auto laneLeft = static_cast<int>(std::lround(static_cast<float>(lane) * laneWidth));

				if (lane > 0 && x == laneLeft && y % 10 < 5)
					color = DIVIDER_COLOR;

				if (y == groundY)
					color = GROUND_COLOR;

				auto reach = std::hypot(fromCenter / GLOW_RADIUS_X, fromGround / GLOW_RADIUS_Y);

				if (reach < 1.0f)
					color = Mix(color, laneColors[lane], (1.0f - reach) * (1.0f - reach) * GLOW_STRENGTH * 2.0f);

				if (std::fabs(fromCenter) <= PAD_HALF_WIDTH && y >= groundY && y < groundY + 3)
					color = laneColors[lane];

				auto edgeX = std::min(x, size.x - 1 - x);
				auto edgeY = std::min(y, size.y - 1 - y);

				if (edgeX == 0 || edgeY == 0)
					color = EDGE_COLOR;

				if ((edgeX < BRACKET_LENGTH && edgeY < BRACKET_THICKNESS) || (edgeY < BRACKET_LENGTH && edgeX < BRACKET_THICKNESS))
					color = ACCENT_COLOR;

				PutPixel(pixels, size.x, x, y, color);
			}
		}

		return pixels;
	}

	/** @brief A particle's colour from birth to death, faded into the card as its alpha drops. */
	std::vector<uint8_t> BuildRampPixels(int width, const Color& start, const Color& end)
	{
		std::vector<uint8_t> pixels(static_cast<size_t>(width) * 4);

		for (auto x = 0; x < width; ++x)
		{
			auto life = static_cast<float>(x) / static_cast<float>(width - 1);
			auto alpha = (start.a + (end.a - start.a) * life) / 255.0f;

			PutPixel(pixels, width, x, 0, Mix(CARD_COLOR, Mix(start, end, life), alpha));
		}

		return pixels;
	}

	/** @brief A rectangle placed in canvas units from its parent's top-left corner. */
	ObjectHandle<GameObject> CreateBox(const ObjectHandle<GameObject>& parent, const Vector2F& position, const Vector2F& size)
	{
		auto boxObject = GameObject::Instantiate<GameObject>();
		boxObject->SetParent(parent);

		auto rect = boxObject->AddComponent<RectTransform>();
		rect->SetAnchorPreset(UIAnchor::TOP_LEFT);
		rect->SetAnchoredPosition(position);
		rect->SetSizeDelta(size);

		return boxObject;
	}

	/** @brief One line of text placed in canvas units from its parent's top-left corner. */
	ComponentHandle<Text> CreateCaption(
		const ObjectHandle<GameObject>& parent,
		const std::string& value,
		const Vector2F& position,
		const Vector2F& size,
		float fontSize,
		const Color& color,
		TextAlignment alignment = TextAlignment::LEFT)
	{
		auto text = CreateBox(parent, position, size)->AddComponent<Text>();
		text->SetText(value);
		text->SetFontSize(fontSize);
		text->SetColor(color);
		text->SetAlignment(alignment);
		text->SetWordWrap(false);

		return text;
	}

	ObjectHandle<ButtonBlueprint> CreateButton(
		const ObjectHandle<GameObject>& parent,
		const std::string& label,
		const Vector2F& position,
		const Vector2F& size)
	{
		auto button = GameObject::Instantiate<ButtonBlueprint>(label, UIAnchor::TOP_LEFT, position, size);
		button->SetParent(parent);

		return button;
	}
}


void ParticleShowcaseScene::CreateStage(const ObjectHandle<GameObject>& canvasObject)
{
	// One emitter per built-in preset, laid out left to right.
	const std::array<std::pair<std::string, ParticleEmitterProperties>, PRESET_COUNT> presets =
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

	auto coreContext = SceneManager::GetCoreContext();
	auto target = coreContext.renderer->GetResolutionTarget();
	auto targetCenter = Vector2F(static_cast<float>(target.x), static_cast<float>(target.y)) * 0.5f;

	auto stageBottom = canvasSize.y - SCREEN_MARGIN - DOCK_HEIGHT - DOCK_GAP - CARD_HEIGHT - CARD_GAP;

	// Whole pixels, so the stage is sampled 1:1 and its lines stay sharp.
	auto left = static_cast<int>(std::round(SCREEN_MARGIN * uiScale));
	auto top = left;

	auto size = Vector2I(
		2 * static_cast<int>(std::round((static_cast<float>(target.x) - left * 2) * 0.5f)),
		2 * static_cast<int>(std::round((stageBottom * uiScale - top) * 0.5f)));

	auto groundY = static_cast<int>(std::round(size.y * EMITTER_HEIGHT_FRACTION));
	auto laneWidth = static_cast<float>(size.x) / static_cast<float>(PRESET_COUNT);

	std::vector<Color> laneColors;

	// The world camera is centred on its transform (screen = world + resolution * 0.5),
	// while the stage is measured on screen, so positions need the offset subtracted.
	for (size_t i = 0; i < presets.size(); ++i)
	{
		const auto& properties = presets[i].second;

		auto screenX = left + (static_cast<float>(i) + 0.5f) * laneWidth;
		auto screenY = static_cast<float>(top + groundY);

		auto emitterObj = GameObject::Instantiate<GameObject>();
		emitterObj->GetTransform()->SetWorldPosition({ screenX - targetCenter.x, screenY - targetCenter.y });

		lanes[i].base = properties;
		lanes[i].emitter = emitterObj->AddComponent<ParticleEmitter>(properties);

		// A colour from early in a particle's life, which stands for the preset better than its first
		laneColors.push_back(Mix(properties.startColor, properties.endColor, 0.35f));
	}

	if (coreContext.textureManager != nullptr)
	{
		auto stageObject = GameObject::Instantiate<GameObject>();
		stageObject->GetTransform()->SetWorldPosition({
			left + size.x * 0.5f - targetCenter.x,
			top + size.y * 0.5f - targetCenter.y });

		auto sprite = stageObject->AddComponent<SpriteRenderer>(
			coreContext.textureManager->RegisterGeneratedTexture(BuildStagePixels(size, groundY, laneColors), size));
		sprite->SetDrawSize(size);

		// Behind every emitter, including Dust, which sorts below ordinary sprites
		sprite->SetSortOrder(sprite->GetSortOrder() - 10);
	}

	auto captionLeft = SCREEN_MARGIN + CAPTION_INSET;
	auto captionTop = SCREEN_MARGIN + CAPTION_INSET;
	auto captionRight = canvasSize.x - SCREEN_MARGIN - CAPTION_INSET;

	auto title = CreateCaption(canvasObject, "Particle Emitter Showcase",
		{ captionLeft, captionTop }, { 900.0f, 40.0f }, 32.0f, TEXT_COLOR);
	title->GetGameObject()->GetComponent<RectTransform>()->AddClass("title");

	CreateCaption(canvasObject, "Five built-in presets, one ParticleEmitter each",
		{ captionLeft, captionTop + 46.0f }, { 600.0f, 20.0f }, 16.0f, MUTED_COLOR);

	totalText = CreateCaption(canvasObject, "0",
		{ captionRight - 300.0f, captionTop }, { 300.0f, 40.0f }, 32.0f, ACCENT_COLOR, TextAlignment::RIGHT);

	CreateCaption(canvasObject, "particles alive",
		{ captionRight - 300.0f, captionTop + 46.0f }, { 300.0f, 20.0f }, 16.0f, MUTED_COLOR, TextAlignment::RIGHT);

	for (size_t i = 0; i < presets.size(); ++i)
	{
		CreateLaneCard(canvasObject, i, presets[i].first);
	}
}

void ParticleShowcaseScene::CreateLaneCard(const ObjectHandle<GameObject>& canvasObject, size_t index, const std::string& name)
{
	auto& lane = lanes[index];

	auto laneWidth = (canvasSize.x - SCREEN_MARGIN * 2.0f) / static_cast<float>(PRESET_COUNT);
	auto cardWidth = laneWidth - CARD_GAP;
	auto cardTop = canvasSize.y - SCREEN_MARGIN - DOCK_HEIGHT - DOCK_GAP - CARD_HEIGHT;
	auto innerWidth = cardWidth - CARD_PADDING * 2.0f;
	auto meterWidth = innerWidth - ACTION_WIDTH - CARD_PADDING;

	auto card = CreateBox(canvasObject,
		{ SCREEN_MARGIN + laneWidth * static_cast<float>(index) + CARD_GAP * 0.5f, cardTop },
		{ cardWidth, CARD_HEIGHT });
	card->GetComponent<RectTransform>()->AddClass("lane-card");
	card->AddComponent<Image>();

	CreateCaption(card, name, { CARD_PADDING, 14.0f }, { innerWidth * 0.6f, 24.0f }, 20.0f, TEXT_COLOR);

	CreateCaption(card, IsOneShot(lane.base) ? "one-shot" : "continuous",
		{ CARD_PADDING + innerWidth * 0.5f, 18.0f }, { innerWidth * 0.5f, 18.0f }, 14.0f, DIM_COLOR, TextAlignment::RIGHT);

	// Colour over life, read left to right
	if (auto* textureManager = SceneManager::GetCoreContext().textureManager; textureManager != nullptr)
	{
		auto rampWidth = static_cast<int>(innerWidth);

		auto ramp = CreateBox(card, { CARD_PADDING, 46.0f }, { innerWidth, RAMP_HEIGHT });
		ramp->AddComponent<Image>()->SetSprite(textureManager->RegisterGeneratedTexture(
			BuildRampPixels(rampWidth, lane.base.startColor, lane.base.endColor),
			Vector2I(rampWidth, 1)));
	}

	lane.countText = CreateCaption(card, "", { CARD_PADDING, 68.0f }, { meterWidth, 18.0f }, 14.0f, MUTED_COLOR);

	auto meterTrack = CreateBox(card, { CARD_PADDING, 94.0f }, { meterWidth, METER_HEIGHT });
	meterTrack->AddComponent<Image>()->SetColor(Color{ 0x2a, 0x2a, 0x31, 255 });

	auto meterFill = CreateBox(card, { CARD_PADDING, 94.0f }, { 0.0f, METER_HEIGHT });
	meterFill->AddComponent<Image>()->SetColor(Mix(lane.base.startColor, lane.base.endColor, 0.35f));
	lane.meterFill = meterFill->GetComponent<RectTransform>();

	auto actionButton = CreateButton(card,
		IsOneShot(lane.base) ? "Burst" : "Pause",
		{ cardWidth - CARD_PADDING - ACTION_WIDTH, 68.0f },
		{ ACTION_WIDTH, ACTION_HEIGHT });
	actionButton->GetComponent<RectTransform>()->AddClass("lane-button");

	lane.actionText = actionButton->GetLabel();

	auto button = actionButton->GetButton();
	button->OnClick.AddHandle(button, [this, index]() { RunLaneAction(index); });
}

void ParticleShowcaseScene::CreateModifierSlider(
	const ObjectHandle<GameObject>& dock,
	const std::string& label,
	const Vector2F& position,
	float sliderWidth,
	float minPercent,
	float maxPercent,
	float Modifiers::* target)
{
	auto row = CreateBox(dock, position, { LABEL_WIDTH + ROW_GAP + sliderWidth + SLIDER_VALUE_RESERVE, ROW_HEIGHT });
	row->GetComponent<RectTransform>()->AddClass("row");
	row->AddComponent<HorizontalLayoutGroup>()->SetSpacing(ROW_GAP);

	auto labelObject = GameObject::Instantiate<GameObject>();
	labelObject->SetParent(row);

	// Shorter than the row, so the row's alignment centres it against the slider
	labelObject->AddComponent<RectTransform>()->SetSizeDelta({ LABEL_WIDTH, ROW_HEIGHT * 0.6f });

	auto labelText = labelObject->AddComponent<Text>();
	labelText->SetText(label);
	labelText->SetFontSize(16.0f);
	labelText->SetColor(LABEL_COLOR);
	labelText->SetAlignment(TextAlignment::LEFT);
	labelText->SetWordWrap(false);

	auto sliderObject = GameObject::Instantiate<SliderBlueprint>(
		Vector2F(sliderWidth, SLIDER_HEIGHT),
		minPercent,
		maxPercent,
		100.0f);
	sliderObject->SetParent(row);
	sliderObject->SetValueSuffix("%");

	auto slider = sliderObject->GetSlider();
	slider->OnValueChanged.AddHandle(slider, [this, target](float percent)
	{
		modifiers.*target = percent / 100.0f;

		ApplyModifiers();
	});

	sliders.push_back(slider);
}

void ParticleShowcaseScene::CreateDock(const ObjectHandle<GameObject>& canvasObject)
{
	auto dockWidth = canvasSize.x - SCREEN_MARGIN * 2.0f;

	auto dock = CreateBox(canvasObject,
		{ SCREEN_MARGIN, canvasSize.y - SCREEN_MARGIN - DOCK_HEIGHT },
		{ dockWidth, DOCK_HEIGHT });
	dock->GetComponent<RectTransform>()->AddClass("card");
	dock->GetComponent<RectTransform>()->AddClass("particle-dock");
	dock->AddComponent<Image>();

	// --- What the sliders are ---
	auto heading = CreateCaption(dock, "All emitters", { DOCK_PADDING, 32.0f }, { INTRO_WIDTH, 22.0f }, 14.0f, MUTED_COLOR);
	heading->GetGameObject()->GetComponent<RectTransform>()->AddClass("dock-heading");

	CreateCaption(dock, "Scales each preset's own values.", { DOCK_PADDING, 72.0f }, { INTRO_WIDTH, 20.0f }, 16.0f, LABEL_COLOR);
	CreateCaption(dock, "100% is how the scene opened.", { DOCK_PADDING, 96.0f }, { INTRO_WIDTH, 20.0f }, 16.0f, LABEL_COLOR);
	CreateCaption(dock, "Emission applies to continuous ones.", { DOCK_PADDING, 144.0f }, { INTRO_WIDTH, 18.0f }, 14.0f, DIM_COLOR);

	// --- Sliders, two columns ---
	auto slidersLeft = DOCK_PADDING + INTRO_WIDTH + COLUMN_GAP;
	auto actionsLeft = dockWidth - DOCK_PADDING - ACTIONS_WIDTH;
	auto cellWidth = (actionsLeft - COLUMN_GAP - slidersLeft - COLUMN_GAP) * 0.5f;
	auto sliderWidth = cellWidth - LABEL_WIDTH - ROW_GAP - SLIDER_VALUE_RESERVE;
	auto secondColumn = slidersLeft + cellWidth + COLUMN_GAP;

	CreateModifierSlider(dock, "Emission", { slidersLeft, 36.0f }, sliderWidth, 0.0f, 200.0f, &Modifiers::emission);
	CreateModifierSlider(dock, "Particle size", { secondColumn, 36.0f }, sliderWidth, 25.0f, 150.0f, &Modifiers::size);
	CreateModifierSlider(dock, "Speed", { slidersLeft, 36.0f + ROW_PITCH }, sliderWidth, 25.0f, 150.0f, &Modifiers::speed);
	CreateModifierSlider(dock, "Gravity", { secondColumn, 36.0f + ROW_PITCH }, sliderWidth, -100.0f, 200.0f, &Modifiers::gravity);

	auto autoTop = 36.0f + ROW_PITCH * 2.0f;

	CreateCaption(dock, "Auto burst", { slidersLeft, autoTop + 6.0f }, { LABEL_WIDTH, 20.0f }, 16.0f, LABEL_COLOR);

	auto toggleBox = CreateBox(dock, { slidersLeft + LABEL_WIDTH + ROW_GAP, autoTop + 5.0f }, { TOGGLE_SIZE, TOGGLE_SIZE });
	autoBurstToggle = toggleBox->AddComponent<Toggle>();
	autoBurstToggle->SetIsOn(true);
	autoBurstToggle->OnValueChanged.AddHandle(autoBurstToggle, [this](bool isOn)
	{
		// Fires straight away on being switched on, rather than after the first interval
		autoBurstTimer = isOn ? AUTO_BURST_INTERVAL : 0.0f;
	});

	// --- Actions ---
	auto burstButtonObj = CreateButton(dock, "Burst", { actionsLeft, 32.0f }, { ACTIONS_WIDTH, 64.0f });
	burstButtonObj->GetComponent<RectTransform>()->AddClass("primary");

	auto burstButton = burstButtonObj->GetButton();
	burstButton->OnClick.AddHandle(burstButton, [this]() { BurstAll(); });

	auto halfWidth = (ACTIONS_WIDTH - CARD_GAP) * 0.5f;

	auto resetButton = CreateButton(dock, "Reset", { actionsLeft, 116.0f }, { halfWidth, 52.0f })->GetButton();
	resetButton->OnClick.AddHandle(resetButton, [this]() { ResetControls(); });

	auto backButton = CreateButton(dock, "Back", { actionsLeft + halfWidth + CARD_GAP, 116.0f }, { halfWidth, 52.0f })->GetButton();
	backButton->OnClick.AddHandle(backButton, []() { SceneManager::LoadScene<ExampleScene>(); });

	// A controller needs a navigator to reach the UI at all; the keyboard already gets there on its own.
	canvasObject->AddComponent<PlayerInput>("Player1");

	auto navigator = canvasObject->AddComponent<UINavigator>();
	navigator->SetFirstSelected(burstButton);
}

void ParticleShowcaseScene::ApplyModifiers()
{
	for (auto& lane : lanes)
	{
		if (!lane.emitter)
			continue;

		auto properties = lane.base;

		properties.startSizeMin *= modifiers.size;
		properties.startSizeMax *= modifiers.size;
		properties.startSpeedMin *= modifiers.speed;
		properties.startSpeedMax *= modifiers.speed;
		properties.gravity *= modifiers.gravity;

		if (!IsOneShot(properties))
		{
			properties.emissionRate *= modifiers.emission;

			// Room for the extra particles, or the cap would swallow anything above 100%
			properties.maxParticles = static_cast<int>(properties.maxParticles * std::max(1.0f, modifiers.emission));
		}

		lane.emitter->SetProperties(properties);
		lane.shownCount = -1;
	}
}

void ParticleShowcaseScene::RunLaneAction(size_t index)
{
	auto& lane = lanes[index];

	if (!lane.emitter)
		return;

	if (IsOneShot(lane.base))
	{
		lane.emitter->Burst(lane.emitter->GetProperties().burstCount);

		return;
	}

	lane.isPaused = !lane.isPaused;

	if (lane.isPaused)
	{
		lane.emitter->Stop();
	}
	else
	{
		lane.emitter->Play();
	}

	lane.actionText->SetText(lane.isPaused ? "Resume" : "Pause");
}

void ParticleShowcaseScene::ResetControls()
{
	// Each slider reports the change, which writes the modifier and re-applies it
	for (const auto& slider : sliders)
	{
		slider->SetValue(100.0f);
	}

	autoBurstToggle->SetIsOn(false);

	for (size_t i = 0; i < lanes.size(); ++i)
	{
		if (lanes[i].isPaused)
		{
			RunLaneAction(i);
		}
	}
}

void ParticleShowcaseScene::BurstAll()
{
	for (auto& lane : lanes)
	{
		if (!lane.emitter)
			continue;

		lane.emitter->Burst(lane.emitter->GetProperties().burstCount);
	}
}

void ParticleShowcaseScene::Enter()
{
	// Camera (without one, nothing will render!)
	auto cameraObj = GameObject::Instantiate<GameObject>();
	cameraObj->AddComponent<Camera>();

	// Canvas
	auto canvasObject = GameObject::Instantiate<GameObject>();
	auto canvas = canvasObject->AddComponent<Canvas>();
	canvas->LoadStyleSheet(std::string(Constants::Paths::Files::THEME_STYLESHEET));
	canvas->LoadStyleSheet(std::string(Constants::Paths::Files::EXAMPLE_STYLESHEET));
	canvas->LoadStyleSheet(std::string(Constants::Paths::Files::PARTICLES_STYLESHEET));

	// The canvas has not been initialised yet, so this works out the scale factor it will arrive at.
	auto target = SceneManager::GetCoreContext().renderer->GetResolutionTarget();
	auto reference = canvas->GetReferenceResolution();

	uiScale = std::sqrt(
		(static_cast<float>(target.x) / static_cast<float>(reference.x))
		* (static_cast<float>(target.y) / static_cast<float>(reference.y)));

	canvasSize = Vector2F(static_cast<float>(target.x), static_cast<float>(target.y)) * (1.0f / uiScale);

	CreateStage(canvasObject);
	CreateDock(canvasObject);
}

void ParticleShowcaseScene::Update(float deltaTime)
{
	Scene::Update(deltaTime);

	if (autoBurstToggle != nullptr && autoBurstToggle->IsOn())
	{
		autoBurstTimer += deltaTime;

		if (autoBurstTimer >= AUTO_BURST_INTERVAL)
		{
			autoBurstTimer = 0.0f;

			BurstAll();
		}
	}

	auto total = 0;

	auto laneWidth = (canvasSize.x - SCREEN_MARGIN * 2.0f) / static_cast<float>(PRESET_COUNT);
	auto meterWidth = laneWidth - CARD_GAP - CARD_PADDING * 3.0f - ACTION_WIDTH;

	for (auto& lane : lanes)
	{
		if (!lane.emitter)
			continue;

		auto count = static_cast<int>(lane.emitter->GetAliveCount());

		total += count;

		if (count == lane.shownCount)
			continue;

		lane.shownCount = count;

		auto capacity = std::max(1, lane.emitter->GetProperties().maxParticles);

		lane.countText->SetText(std::to_string(count) + " / " + std::to_string(capacity));
		lane.meterFill->SetSizeDelta({ meterWidth * static_cast<float>(count) / static_cast<float>(capacity), METER_HEIGHT });
	}

	if (total != shownTotal && totalText != nullptr)
	{
		shownTotal = total;

		totalText->SetText(std::to_string(total));
	}
}