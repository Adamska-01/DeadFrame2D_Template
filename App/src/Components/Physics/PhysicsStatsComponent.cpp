#include "Components/Physics/PhysicsStatsComponent.h"
#include "Utilities/Text/TextFormat.h"
#include <Core/Context/Systems/Physics/PhysicsEngine2D.h>
#include <string>


using namespace DF2D::Core;
using namespace DF2D::Engine;


PhysicsStatsComponent::PhysicsStatsComponent(
	const ComponentHandle<BodyDropperComponent>& dropper,
	PhysicsEngine2D* physicsEngine,
	const ComponentHandle<Text>& bodiesText,
	const ComponentHandle<Text>& gravityText)
	: dropper(dropper),
	physicsEngine(physicsEngine),
	bodiesText(bodiesText),
	gravityText(gravityText)
{
}

void PhysicsStatsComponent::Update(float deltaTime)
{
	if (dropper == nullptr || bodiesText == nullptr || gravityText == nullptr)
		return;

	auto gravityY = physicsEngine != nullptr ? physicsEngine->GetGravity().y : 0.0f;

	bodiesText->SetText(std::to_string(dropper->GetBodyCount()) + " / " + std::to_string(dropper->GetMaxBodies()));
	gravityText->SetText(TextFormat::Decimal(gravityY, 1) + " m/s2");
}