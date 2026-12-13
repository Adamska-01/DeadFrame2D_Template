#include "Components/Particles/ParticleLanesComponent.h"
#include <algorithm>
#include <string>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace Constants::ParticlesLayout;


ParticleLanesComponent::ParticleLanesComponent(float meterWidth)
	: meterWidth(meterWidth)
{
}

void ParticleLanesComponent::ApplyModifiers()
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

		// Only continuous emitters have an emission rate
		if (properties.loop)
		{
			properties.emissionRate *= modifiers.emission;

			// Raise the cap too, or extra particles are dropped
			properties.maxParticles = static_cast<int>(properties.maxParticles * std::max(1.0f, modifiers.emission));
		}

		lane.emitter->SetProperties(properties);
		lane.shownCount = -1;
	}
}

void ParticleLanesComponent::UpdateAutoBurst(float deltaTime)
{
	if (autoBurstToggle == nullptr || !autoBurstToggle->IsOn())
		return;

	autoBurstTimer += deltaTime;

	if (autoBurstTimer >= AUTO_BURST_INTERVAL)
	{
		autoBurstTimer = 0.0f;

		BurstAll();
	}
}

void ParticleLanesComponent::UpdateReadouts()
{
	auto total = 0;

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
		auto fraction = static_cast<float>(count) / static_cast<float>(capacity);

		lane.countText->SetText(std::to_string(count) + " / " + std::to_string(capacity));
		lane.meterFill->SetSizeDelta({ meterWidth * fraction, METER_HEIGHT });
	}

	if (total != shownTotal && totalText != nullptr)
	{
		shownTotal = total;

		totalText->SetText(std::to_string(total));
	}
}

void ParticleLanesComponent::Update(float deltaTime)
{
	UpdateAutoBurst(deltaTime);
	UpdateReadouts();
}

ParticleLane& ParticleLanesComponent::GetLane(size_t index)
{
	return lanes[index];
}

void ParticleLanesComponent::SetTotalText(const ComponentHandle<Text>& text)
{
	totalText = text;
}

void ParticleLanesComponent::AddSlider(const ComponentHandle<Slider>& slider)
{
	sliders.push_back(slider);
}

void ParticleLanesComponent::SetAutoBurstToggle(const ComponentHandle<Toggle>& toggle)
{
	autoBurstToggle = toggle;
}

void ParticleLanesComponent::SetModifier(float ParticleModifiers::* modifier, float value)
{
	modifiers.*modifier = value;

	ApplyModifiers();
}

void ParticleLanesComponent::RestartAutoBurst(bool isOn)
{
	autoBurstTimer = isOn ? AUTO_BURST_INTERVAL : 0.0f;
}

void ParticleLanesComponent::RunLaneAction(size_t index)
{
	auto& lane = lanes[index];

	if (!lane.emitter)
		return;

	if (!lane.base.loop)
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

void ParticleLanesComponent::BurstAll()
{
	for (auto& lane : lanes)
	{
		if (!lane.emitter)
			continue;

		lane.emitter->Burst(lane.emitter->GetProperties().burstCount);
	}
}

void ParticleLanesComponent::Reset()
{
	// Each slider change also updates the emitters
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