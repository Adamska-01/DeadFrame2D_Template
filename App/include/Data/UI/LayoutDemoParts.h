#pragma once
#include <Engine/ECS/Component/UI/Layout/GridLayoutGroup.h>
#include <Engine/ECS/Component/UI/Layout/LayoutElement.h>
#include <Engine/ECS/Component/UI/Layout/LayoutGroup.h>
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>
#include <vector>


/** @brief The layout groups of the layout section, and the controls' targets among them. */
struct LayoutDemoParts
{
	std::vector<DF2D::Engine::ComponentHandle<DF2D::Engine::LayoutGroup>> groups;

	std::vector<DF2D::Engine::ComponentHandle<DF2D::Engine::LayoutGroup>> alignedGroups;

	DF2D::Engine::ComponentHandle<DF2D::Engine::GridLayoutGroup> grid;

	DF2D::Engine::ComponentHandle<DF2D::Engine::LayoutElement> growingTile;
};