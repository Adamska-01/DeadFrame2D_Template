#pragma once
#include <Core/Math/Vector2.h>
#include <Engine/ECS/Component/UI/RectTransform.h>
#include <Engine/ECS/Component/UI/Text.h>
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>


/**
 * @brief One track on the stage: a marker that a coroutine moves, and the text it reports in.
 */
struct DemoLane
{
	DF2D::Engine::ComponentHandle<DF2D::Engine::RectTransform> marker;

	/** @brief The second runner of the hand-off. Empty in every other lane. */
	DF2D::Engine::ComponentHandle<DF2D::Engine::RectTransform> partnerMarker;

	DF2D::Engine::ComponentHandle<DF2D::Engine::Text> status;

	/** @brief Where the marker's top-left corner rests at each end of the track. */
	DF2D::Core::Vector2F start;

	DF2D::Core::Vector2F end;

	bool isRunning = false;
};