#pragma once
#include "Data/Coroutines/DemoLane.h"
#include <array>
#include <Core/Math/Vector2.h>
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <Engine/ECS/Entity/Object/Handle/ObjectHandle.h>


/** @brief The panel holding the lanes. */
struct CoroutineStage
{
	static constexpr size_t LANE_COUNT = 6;


	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> panel;

	/** @brief In canvas units. */
	DF2D::Core::Vector2F size;

	std::array<DemoLane, LANE_COUNT> lanes;
};