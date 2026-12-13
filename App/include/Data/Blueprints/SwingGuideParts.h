#pragma once
#include <Engine/ECS/Component/Rendering/SpriteRenderer.h>
#include <Engine/ECS/Component/UI/RectTransform.h>
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <Engine/ECS/Entity/Object/Handle/ObjectHandle.h>


/** @brief The objects a swing guide moves. The caller creates them. */
struct SwingGuideParts
{
	DF2D::Engine::ComponentHandle<DF2D::Engine::SpriteRenderer> rail;

	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> topCap;

	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> bottomCap;

	DF2D::Engine::ComponentHandle<DF2D::Engine::RectTransform> title;

	DF2D::Engine::ComponentHandle<DF2D::Engine::RectTransform> subtitle;
};