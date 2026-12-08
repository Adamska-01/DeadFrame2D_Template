#include "Blueprints/SwingStationBlueprint.h"
#include "Components/SwingGuideComponent.h"
#include <Core/Context/Systems/Graphics/TextureManager.h>
#include <Core/Context/Systems/Rendering/Renderer.h>
#include <Core/Math/Color.h>
#include <cstdint>
#include <cstdio>
#include <Data/Components/UI/Layout/UIAnchor.h>
#include <Engine/ECS/Component/Rendering/SpriteRenderer.h>
#include <Engine/ECS/Component/Transform.h>
#include <Engine/ECS/Component/UI/RectTransform.h>
#include <Engine/ECS/Component/UI/Text.h>
#include <Utilities/Debugging/Guards.h>
#include <vector>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Data;
using namespace DF2D::Utilities;


namespace
{
	/** @brief On-sheet size of an instance at 100%: larger than the source image, to be the focus. */
	constexpr int INSTANCE_DRAW_SIZE = 88;

	constexpr int RAIL_WIDTH = 2;
	constexpr int CAP_WIDTH = 28;
	constexpr int CAP_HEIGHT = 2;

	constexpr float LABEL_WIDTH = 140.0f;

	const Color RAIL_COLOR{ 0x55, 0x55, 0x5f, 255 };
	const Color CAP_COLOR{ 0xe0, 0xa0, 0x30, 255 };
	const Color TITLE_COLOR{ 0xe8, 0xe8, 0xec, 255 };
	const Color SUBTITLE_COLOR{ 0x6a, 0x6a, 0x74, 255 };


	/** @brief A child sprite of one flat colour, drawn behind the instance. */
	ComponentHandle<SpriteRenderer> CreateBar(
		const ObjectHandle<GameObject>& parent,
		TextureManager& textureManager,
		const Vector2I& size,
		const Color& color,
		int sortOffset)
	{
		std::vector<uint8_t> pixels;

		for (auto i = 0; i < size.x * size.y; ++i)
		{
			pixels.insert(pixels.end(), { color.r, color.g, color.b, color.a });
		}

		auto barObject = GameObject::Instantiate<GameObject>();
		barObject->SetParent(parent);
		barObject->GetTransform()->SetLocalPosition(Vector2F::Zero);

		auto sprite = barObject->AddComponent<SpriteRenderer>(textureManager.RegisterGeneratedTexture(pixels, size));
		sprite->SetDrawSize(size);
		sprite->SetSortOrder(sprite->GetSortOrder() + sortOffset);

		return sprite;
	}

	/** @brief One centred line of text on the canvas. The guide decides where it goes. */
	ComponentHandle<RectTransform> CreateLabel(
		const ObjectHandle<GameObject>& canvasObject,
		const std::string& value,
		float fontSize,
		const Color& color)
	{
		auto labelObject = GameObject::Instantiate<GameObject>();
		labelObject->SetParent(canvasObject);

		auto rect = labelObject->AddComponent<RectTransform>();
		rect->SetAnchorPreset(UIAnchor::TOP_LEFT);
		rect->SetSizeDelta({ LABEL_WIDTH, fontSize + 4.0f });

		auto text = labelObject->AddComponent<Text>();
		text->SetText(value);
		text->SetFontSize(fontSize);
		text->SetColor(color);
		text->SetAlignment(TextAlignment::CENTER);
		text->SetWordWrap(false);

		return rect;
	}
}


SwingStationBlueprint::SwingStationBlueprint(
	const ObjectHandle<GameObject>& canvasObject,
	const std::string& title,
	float phase,
	float uiScale)
{
	auto* textureManager = Guard::AgainstNullAssignment(CoreContext().textureManager, NAME_OF(textureManager));
	auto* renderer = Guard::AgainstNullAssignment(CoreContext().renderer, NAME_OF(renderer));

	auto self = GetObjectHandle();

	SwingGuideComponent::Parts parts;

	parts.rail = CreateBar(self, *textureManager, { RAIL_WIDTH, CAP_HEIGHT }, RAIL_COLOR, -5);
	parts.topCap = CreateBar(self, *textureManager, { CAP_WIDTH, CAP_HEIGHT }, CAP_COLOR, -4)->GetGameObject();
	parts.bottomCap = CreateBar(self, *textureManager, { CAP_WIDTH, CAP_HEIGHT }, CAP_COLOR, -4)->GetGameObject();

	instance = GameObject::Instantiate<ExampleBlueprint>(Vector2F::Zero, phase);
	instance->SetParent(self);
	instance->GetTransform()->SetLocalPosition(Vector2F::Zero);

	if (auto sprite = instance->GetComponent<SpriteRenderer>(); sprite != nullptr)
	{
		sprite->SetDrawSize(Vector2I(INSTANCE_DRAW_SIZE, INSTANCE_DRAW_SIZE));
	}

	char phaseText[32];
	std::snprintf(phaseText, sizeof(phaseText), "phase %.1f", phase);

	parts.title = CreateLabel(canvasObject, title, 18.0f, TITLE_COLOR);
	parts.subtitle = CreateLabel(canvasObject, phaseText, 14.0f, SUBTITLE_COLOR);

	auto target = renderer->GetResolutionTarget();

	AddComponent<SwingGuideComponent>(
		instance->GetMotion(),
		parts,
		Vector2F(static_cast<float>(target.x) * 0.5f, static_cast<float>(target.y) * 0.5f),
		uiScale);
}

ObjectHandle<ExampleBlueprint> SwingStationBlueprint::GetInstance() const
{
	return instance;
}
