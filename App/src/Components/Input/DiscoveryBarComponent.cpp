#include "Components/Input/DiscoveryBarComponent.h"
#include "Constants/UI/Palette.h"
#include "Utilities/UI/UIFactory.h"


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Data;


namespace
{
	constexpr float CARD_HEIGHT = 50.0f;

	constexpr float CARD_GAP = 10.0f;

	constexpr float GLOW_SECONDS = 0.35f;

	struct Hint
	{
		const char* title;

		const char* how;
	};

	/** @brief Same order as Discovery. */
	const Hint HINTS[] =
	{
		{ "Drive", "WASD, arrows, d-pad or left stick" },
		{ "Boost", "Hold Shift, or squeeze RT" },
		{ "Shoot", "Hold click, or aim with right stick and hold RB" },
		{ "Pulse", "Space, right click or A" },
		{ "Slingshot", "Drag the orb, or hold LT and pull right stick" }
	};
}


void DiscoveryBarComponent::Update(float deltaTime)
{
	for (size_t i = 0; i < COUNT; ++i)
	{
		if (glow[i] <= 0.0f)
			continue;

		glow[i] -= deltaTime;

		if (glow[i] <= 0.0f)
		{
			cards[i].Set(false);
		}
	}
}

void DiscoveryBarComponent::Build(const Vector2F& origin, float width)
{
	auto self = GetGameObject();
	auto cardWidth = (width - CARD_GAP * (COUNT - 1)) / COUNT;

	for (size_t i = 0; i < COUNT; ++i)
	{
		auto box = UIFactory::CreateBox(self, origin + Vector2F((cardWidth + CARD_GAP) * i, 0.0f), { cardWidth, CARD_HEIGHT }, "discovery");

		UIFactory::CreateLabel(box->GetGameObject(), HINTS[i].title, { 0.0f, 7.0f }, { cardWidth - 2.0f, 20.0f }, 17.0f);
		UIFactory::CreateLabel(box->GetGameObject(), HINTS[i].how, { 0.0f, 29.0f }, { cardWidth - 2.0f, 16.0f }, 12.0f, Constants::Palette::MUTED_COLOR);

		cards[i].box = box;
	}
}

void DiscoveryBarComponent::Report(Discovery discovery)
{
	auto index = static_cast<size_t>(discovery);

	if (index >= COUNT)
		return;

	// The outline stays on to show it was done
	if (cards[index].box != nullptr)
	{
		cards[index].box->SetClass("used", true);
	}

	glow[index] = GLOW_SECONDS;
	cards[index].Set(true);
}