#include "Blueprints/SwingStationBlueprint.h"
#include "Components/SwingGuideComponent.h"
#include "Constants/UI/Palette.h"
#include "Utilities/Rendering/PixelImage.h"
#include "Utilities/Scene/SceneSetup.h"
#include "Utilities/Text/TextFormat.h"
#include "Utilities/UI/UIFactory.h"
#include <Engine/ECS/Component/Rendering/SpriteRenderer.h>
#include <Engine/ECS/Component/Transform.h>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace Constants::Palette;


namespace
{
	/** @brief Instance size at 100%. Bigger than the image, so it stands out. */
	constexpr int INSTANCE_DRAW_SIZE = 88;

	constexpr int RAIL_WIDTH = 2;

	constexpr int CAP_WIDTH = 28;

	constexpr int CAP_HEIGHT = 2;

	constexpr float LABEL_WIDTH = 140.0f;

	const Color RAIL_COLOR{ 0x55, 0x55, 0x5f, 255 };


	/** @brief A flat colour sprite, drawn behind the instance. */
	ComponentHandle<SpriteRenderer> CreateBar(
		const ObjectHandle<GameObject>& parent,
		const Vector2I& size,
		const Color& color,
		int sortOffset)
	{
		PixelImage image(size);
		image.DrawBorderedRect(color, color, 0);

		auto bar = GameObject::Instantiate<GameObject>();
		bar->SetParent(parent);
		bar->GetTransform()->SetLocalPosition(Vector2F::Zero);

		return SceneSetup::AddSprite(bar, image.Register(), size, sortOffset);
	}

	/** @brief One centred line of text. The guide positions it. */
	ComponentHandle<RectTransform> CreateLabel(
		const ObjectHandle<GameObject>& canvasObject,
		const std::string& value,
		float fontSize,
		const Color& color)
	{
		auto text = UIFactory::CreateLabel(canvasObject, value, Vector2F::Zero,
			{ LABEL_WIDTH, fontSize + 4.0f }, fontSize, color);

		return text->GetGameObject()->GetComponent<RectTransform>();
	}
}


SwingStationBlueprint::SwingStationBlueprint(
	const ObjectHandle<GameObject>& canvasObject,
	const std::string& title,
	float phase,
	float uiScale)
{
	auto self = GetObjectHandle();

	SwingGuideParts parts;

	parts.rail = CreateBar(self, { RAIL_WIDTH, CAP_HEIGHT }, RAIL_COLOR, -5);
	parts.topCap = CreateBar(self, { CAP_WIDTH, CAP_HEIGHT }, ACCENT_COLOR, -4)->GetGameObject();
	parts.bottomCap = CreateBar(self, { CAP_WIDTH, CAP_HEIGHT }, ACCENT_COLOR, -4)->GetGameObject();

	instance = GameObject::Instantiate<ExampleBlueprint>(Vector2F::Zero, phase);
	instance->SetParent(self);
	instance->GetTransform()->SetLocalPosition(Vector2F::Zero);

	if (auto sprite = instance->GetComponent<SpriteRenderer>(); sprite != nullptr)
	{
		sprite->SetDrawSize(Vector2I(INSTANCE_DRAW_SIZE, INSTANCE_DRAW_SIZE));
	}

	parts.title = CreateLabel(canvasObject, title, 18.0f, TEXT_COLOR);
	parts.subtitle = CreateLabel(canvasObject, "phase " + TextFormat::Decimal(phase, 1), 14.0f, DIM_COLOR);

	AddComponent<SwingGuideComponent>(instance->GetMotion(), parts, SceneSetup::GetTargetSize() * 0.5f, uiScale);
}

ObjectHandle<ExampleBlueprint> SwingStationBlueprint::GetInstance() const
{
	return instance;
}