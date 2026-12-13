#include "Builders/Particles/ParticleLaneCardBuilder.h"
#include "Constants/UI/Palette.h"
#include "Utilities/Math/ColorUtils.h"
#include "Utilities/Rendering/PixelImage.h"
#include "Utilities/UI/UIFactory.h"
#include <Engine/ECS/Component/UI/Image.h>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Data;
using namespace Constants::Palette;
using namespace Constants::ParticlesLayout;


namespace
{
	constexpr float ACTION_HEIGHT = 34.0f;

	constexpr float RAMP_HEIGHT = 6.0f;

	const Color CARD_COLOR{ 0x16, 0x16, 0x1a, 255 };

	const Color METER_TRACK_COLOR{ 0x2a, 0x2a, 0x31, 255 };


	/** @brief A particle's colour over its life, faded by its alpha. */
	std::string CreateRampTexture(int width, const Color& start, const Color& end)
	{
		PixelImage image({ width, 1 });

		for (auto x = 0; x < width; ++x)
		{
			auto life = static_cast<float>(x) / static_cast<float>(width - 1);
			auto alpha = (start.a + (end.a - start.a) * life) / 255.0f;

			image.SetPixel(x, 0, ColorUtils::Mix(CARD_COLOR, ColorUtils::Mix(start, end, life), alpha));
		}

		return image.Register();
	}

	ComponentHandle<RectTransform> CreateBar(
		const ObjectHandle<GameObject>& parent,
		const Vector2F& position,
		const Vector2F& size,
		const Color& color)
	{
		auto bar = UIFactory::CreateElement(parent, position, size);
		bar->AddComponent<Image>()->SetColor(color);

		return bar->GetComponent<RectTransform>();
	}
}


namespace ParticleLaneCardBuilder
{
	void Build(
		const ObjectHandle<GameObject>& canvasObject,
		const Vector2F& canvasSize,
		size_t index,
		const std::string& name,
		const ComponentHandle<ParticleLanesComponent>& lanes)
	{
		auto& lane = lanes->GetLane(index);
		auto isOneShot = !lane.base.loop;

		auto laneWidth = (canvasSize.x - SCREEN_MARGIN * 2.0f) / static_cast<float>(PRESET_COUNT);
		auto cardWidth = laneWidth - CARD_GAP;
		auto cardLeft = SCREEN_MARGIN + laneWidth * static_cast<float>(index) + CARD_GAP * 0.5f;
		auto cardTop = canvasSize.y - SCREEN_MARGIN - DOCK_HEIGHT - DOCK_GAP - CARD_HEIGHT;
		auto innerWidth = cardWidth - CARD_PADDING * 2.0f;
		auto meterWidth = innerWidth - ACTION_WIDTH - CARD_PADDING;

		auto card = UIFactory::CreateBox(canvasObject, { cardLeft, cardTop }, { cardWidth, CARD_HEIGHT }, "lane-card")
			->GetGameObject();

		UIFactory::CreateLabel(card, name, { CARD_PADDING, 14.0f }, { innerWidth * 0.6f, 24.0f },
			20.0f, TEXT_COLOR, TextAlignment::LEFT);

		UIFactory::CreateLabel(card, isOneShot ? "one-shot" : "continuous",
			{ CARD_PADDING + innerWidth * 0.5f, 18.0f }, { innerWidth * 0.5f, 18.0f },
			14.0f, DIM_COLOR, TextAlignment::RIGHT);

		// Left to right: birth to death
		auto ramp = UIFactory::CreateElement(card, { CARD_PADDING, 46.0f }, { innerWidth, RAMP_HEIGHT });
		ramp->AddComponent<Image>()->SetSprite(
			CreateRampTexture(static_cast<int>(innerWidth), lane.base.startColor, lane.base.endColor));

		lane.countText = UIFactory::CreateLabel(card, "", { CARD_PADDING, 68.0f }, { meterWidth, 18.0f },
			14.0f, MUTED_COLOR, TextAlignment::LEFT);

		CreateBar(card, { CARD_PADDING, 94.0f }, { meterWidth, METER_HEIGHT }, METER_TRACK_COLOR);
		lane.meterFill = CreateBar(card, { CARD_PADDING, 94.0f }, { 0.0f, METER_HEIGHT },
			ColorUtils::Mix(lane.base.startColor, lane.base.endColor, 0.35f));

		auto actionButton = UIFactory::CreateButton(card, isOneShot ? "Burst" : "Pause",
			{ cardWidth - CARD_PADDING - ACTION_WIDTH, 68.0f }, { ACTION_WIDTH, ACTION_HEIGHT });
		actionButton->GetComponent<RectTransform>()->AddClass("lane-button");

		lane.actionText = actionButton->GetLabel();

		auto button = actionButton->GetButton();
		button->OnClick.AddHandle(button, [lanes, index]() { lanes->RunLaneAction(index); });
	}
}