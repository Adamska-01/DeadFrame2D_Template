#include "Components/SwingGuideComponent.h"
#include <algorithm>
#include <cmath>
#include <Engine/ECS/Component/Transform.h>
#include <Engine/ECS/Entity/Object/Core/GameObject.h>


using namespace DF2D::Core;
using namespace DF2D::Engine;


namespace
{
	constexpr int RAIL_WIDTH = 2;

	constexpr int MIN_RAIL_LENGTH = 2;

	/** @brief Where the labels sit below the swing's centre, unless a long swing pushes them further. */
	constexpr float LABEL_MIN_DROP = 230.0f;

	/** @brief Room below the end of the rail for the largest instance: half its diagonal and a gap. */
	constexpr float LABEL_CLEARANCE = 140.0f;

	/** @brief From the first label to the second, in canvas units. */
	constexpr float LABEL_LINE_OFFSET = 26.0f;
}


SwingGuideComponent::SwingGuideComponent(
	const ComponentHandle<ExampleComponent>& target,
	const Parts& parts,
	const Vector2F& screenCenter,
	float uiScale)
	: target(target),
	parts(parts),
	screenCenter(screenCenter),
	uiScale(uiScale),
	drawnPosition(Vector2F::Zero)
{
}

void SwingGuideComponent::OnGameObjectActiveStateChangedHandler(const ObjectHandle<GameObject>& obj, bool isActive)
{
	parts.title->GetGameObject()->SetActive(isActive);
	parts.subtitle->GetGameObject()->SetActive(isActive);
}

void SwingGuideComponent::Update(float deltaTime)
{
	if (target == nullptr)
		return;

	auto position = GetGameObject()->GetTransform()->GetWorldPosition();
	auto reach = std::round(std::fabs(target->GetAmplitude()));

	if (position != drawnPosition || reach != drawnReach)
	{
		Redraw(position, reach);
	}
}

void SwingGuideComponent::Redraw(const Vector2F& position, float reach)
{
	drawnPosition = position;
	drawnReach = reach;

	parts.rail->SetDrawSize(Vector2I(RAIL_WIDTH, std::max(MIN_RAIL_LENGTH, static_cast<int>(reach) * 2)));

	parts.topCap->GetTransform()->SetLocalPosition({ 0.0f, -reach });
	parts.bottomCap->GetTransform()->SetLocalPosition({ 0.0f, reach });

	auto drop = std::max(LABEL_MIN_DROP, reach + LABEL_CLEARANCE);

	// Each label's rect is centred on the rail by taking half its own width off
	auto labelX = (position.x + screenCenter.x) / uiScale - parts.title->GetSizeDelta().x * 0.5f;
	auto labelY = (position.y + screenCenter.y + drop) / uiScale;

	parts.title->SetAnchoredPosition({ labelX, labelY });
	parts.subtitle->SetAnchoredPosition({ labelX, labelY + LABEL_LINE_OFFSET });
}
