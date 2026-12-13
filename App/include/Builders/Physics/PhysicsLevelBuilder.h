#pragma once
#include "Components/Physics/BoostPadComponent.h"
#include "Data/Physics/PlayArea.h"
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>


/** @brief The fixed parts of the Physics level. */
namespace PhysicsLevelBuilder
{
	/** @brief Floor, ceiling, walls and ramps. */
	void CreatePen(const PlayArea& playArea);

	/** @brief The pad on the floor that launches bodies. */
	DF2D::Engine::ComponentHandle<BoostPadComponent> CreateBoostPad(const PlayArea& playArea, float launchVelocityY);
}