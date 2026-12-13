#include "Components/Blueprints/SwingStationsComponent.h"
#include "Constants/UI/BlueprintLayout.h"
#include "Utilities/Text/TextFormat.h"
#include <cmath>
#include <Engine/ECS/Component/Transform.h>
#include <string>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace Constants::BlueprintLayout;


SwingStationsComponent::SwingStationsComponent(
	const SheetLayout& sheet,
	const std::vector<ObjectHandle<SwingStationBlueprint>>& stations)
	: sheet(sheet),
	stations(stations)
{
}

template <typename ApplyFn>
void SwingStationsComponent::ForEachInstance(ApplyFn&& apply)
{
	for (const auto& station : stations)
	{
		if (station != nullptr)
		{
			apply(station->GetInstance());
		}
	}
}

void SwingStationsComponent::ApplySpin()
{
	auto speed = isSpinReversed ? -spinSpeed : spinSpeed;

	ForEachInstance([speed](const ObjectHandle<ExampleBlueprint>& instance)
	{
		instance->GetMotion()->SetRotationSpeed(speed);
	});

	RefreshReadouts();
}

float SwingStationsComponent::StationX(size_t index) const
{
	auto firstX = sheet.center.x - sheet.instanceSpacing * (static_cast<float>(instanceCount) - 1.0f) * 0.5f;

	return std::round(firstX + sheet.instanceSpacing * static_cast<float>(index));
}

void SwingStationsComponent::RefreshReadouts()
{
	if (countText != nullptr)
	{
		countText->SetText(std::to_string(instanceCount) + " / " + std::to_string(MAX_INSTANCES));
	}

	if (stations.empty() || stations.front() == nullptr || transformText == nullptr || motionText == nullptr)
		return;

	// All instances share the same settings, so read any one
	auto instance = stations.front()->GetInstance();
	auto motion = instance->GetMotion();

	transformText->SetText("scale " + TextFormat::Decimal(instance->GetTransform()->GetWorldScale().x, 2));

	motionText->SetText(
		std::to_string(std::lround(motion->GetRotationSpeed())) + " deg/s, swing "
		+ std::to_string(std::lround(motion->GetAmplitude())));
}

void SwingStationsComponent::SetReadouts(
	const ComponentHandle<Text>& count,
	const ComponentHandle<Text>& transform,
	const ComponentHandle<Text>& motion)
{
	countText = count;
	transformText = transform;
	motionText = motion;

	RefreshReadouts();
}

void SwingStationsComponent::SetInstanceCount(int count)
{
	instanceCount = count;

	for (size_t i = 0; i < stations.size(); ++i)
	{
		if (stations[i] == nullptr)
			continue;

		auto isOnStage = static_cast<int>(i) < count;

		stations[i]->SetActive(isOnStage);

		if (isOnStage)
		{
			stations[i]->GetTransform()->SetWorldPosition({ StationX(i), sheet.center.y });
		}
	}

	RefreshReadouts();
}

void SwingStationsComponent::SetScale(float scale)
{
	ForEachInstance([scale](const ObjectHandle<ExampleBlueprint>& instance)
	{
		instance->GetTransform()->SetWorldScale(Vector2F(scale, scale));
	});

	RefreshReadouts();
}

void SwingStationsComponent::SetSpinSpeed(float degreesPerSecond)
{
	spinSpeed = degreesPerSecond;

	ApplySpin();
}

void SwingStationsComponent::SetSpinReversed(bool isReversed)
{
	isSpinReversed = isReversed;

	ApplySpin();
}

void SwingStationsComponent::SetSwing(float amplitude)
{
	ForEachInstance([amplitude](const ObjectHandle<ExampleBlueprint>& instance)
	{
		instance->GetMotion()->SetAmplitude(amplitude);
	});

	RefreshReadouts();
}