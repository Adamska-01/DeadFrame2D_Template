#pragma once
#include <Engine/ECS/Component/UI/RectTransform.h>
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>


/** @brief A box that lights up while something is on. */
struct Lamp
{
	DF2D::Engine::ComponentHandle<DF2D::Engine::RectTransform> box;

	bool isOn = false;


	/** @brief Only restyles when the state changes. */
	void Set(bool on);
};