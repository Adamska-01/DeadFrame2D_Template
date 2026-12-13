#pragma once
#include <Engine/ECS/Component/UI/RectTransform.h>
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>
#include <Models/Input/Controls/ControllerAxisCode.h>


/** @brief An on-screen trigger that fills as you squeeze it. */
struct TriggerView
{
	DF2D::Models::ControllerAxisCode axis;

	DF2D::Engine::ComponentHandle<DF2D::Engine::RectTransform> fill;

	float shown = 0.0f;
};