#pragma once
#include "Data/Input/PlaygroundBounds.h"
#include "Data/Input/Shot.h"
#include "Gameplay/Playground/TargetField.h"
#include <array>
#include <Core/Math/Vector2.h>


/** @brief The orb's shots, reused instead of recreated. */
class ShotPool
{
private:
	static constexpr size_t COUNT = 24;


	std::array<Shot, COUNT> shots;

	PlaygroundBounds bounds;


public:
	explicit ShotPool(const PlaygroundBounds& bounds);


	void Build(const DF2D::Core::Vector2F& origin);

	/** @return False if every shot is already in flight. */
	bool Fire(const DF2D::Core::Vector2F& origin, const DF2D::Core::Vector2F& direction);

	/** @brief Moves the shots and pops targets they hit. */
	void Update(float deltaTime, TargetField& targets);
};