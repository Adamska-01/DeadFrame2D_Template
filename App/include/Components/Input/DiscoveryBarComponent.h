#pragma once
#include "Data/Input/Discovery.h"
#include "Utilities/UI/Lamp.h"
#include <array>
#include <Core/Math/Vector2.h>
#include <Engine/ECS/Entity/Component/Core/GameComponent.h>


/** @brief Cards listing things to try. */
class DiscoveryBarComponent : public DF2D::Engine::GameComponent
{
	TYPE_INFO(DiscoveryBarComponent, DF2D::Engine::GameComponent);


private:
	static constexpr size_t COUNT = static_cast<size_t>(Discovery::COUNT);

	std::array<Lamp, COUNT> cards;

	std::array<float, COUNT> glow{};


public:
	virtual void Update(float deltaTime) override;


	void Build(const DF2D::Core::Vector2F& origin, float width);

	/** @brief Ticks off one card and flashes it. */
	void Report(Discovery discovery);
};