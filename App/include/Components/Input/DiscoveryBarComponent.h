#pragma once
#include "Components/Input/InputViewCommon.h"
#include <array>
#include <Engine/ECS/Entity/Component/Core/GameComponent.h>


/** @brief Things to try in the playground. Each card lights up for good once it has been done. */
enum class Discovery
{
	MOVE,

	BOOST,

	SHOOT,

	PULSE,

	SLING,

	COUNT
};


/** @brief The row of cards saying what there is to try. */
class DiscoveryBarComponent : public DF2D::Engine::GameComponent
{
	TYPE_INFO(DiscoveryBarComponent, DF2D::Engine::GameComponent);


private:
	static constexpr size_t COUNT = static_cast<size_t>(Discovery::COUNT);

	std::array<InputView::Lamp, COUNT> cards;

	std::array<float, COUNT> glow{};


public:
	/** @brief Draws the cards across the given width. */
	void Build(const DF2D::Core::Vector2F& origin, float width);

	/** @brief Marks one as done and flashes its card. */
	void Report(Discovery discovery);

	virtual void Update(float deltaTime) override;
};