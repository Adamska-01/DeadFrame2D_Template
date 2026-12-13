#pragma once
#include <Engine/ECS/Component/UI/Text.h>
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>


/** @brief Texts that describe the selected showcase. */
struct MenuDetails
{
	DF2D::Engine::ComponentHandle<DF2D::Engine::Text> title;

	DF2D::Engine::ComponentHandle<DF2D::Engine::Text> description;

	/** @brief Only filled for a showcase with no preview. */
	DF2D::Engine::ComponentHandle<DF2D::Engine::Text> placeholder;
};