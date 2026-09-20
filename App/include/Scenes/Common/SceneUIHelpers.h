#pragma once
#include <Core/Math/Color.h>
#include <Core/Math/Vector2.h>
#include <Data/Components/UI/Layout/UIAnchor.h>
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <string>


/**
 * @brief Shared UI helpers for showcase scenes.
 */
namespace SceneUIHelpers
{
	/** @brief Creates a text object under a parent. */
	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> CreateText(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& parent,
		const std::string& text,
		float fontSize,
		const DF2D::Core::Color& color,
		DF2D::Data::UIAnchor anchor,
		const DF2D::Core::Vector2F& anchoredPosition,
		const DF2D::Core::Vector2F& size);

	/** @brief Creates a text label at a normalized canvas position. */
	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> CreateLabel(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& canvas,
		const std::string& text,
		float fontSize,
		const DF2D::Core::Vector2F& anchor,
		float width);

	/** @brief Creates a styled button under a parent. */
	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> CreateButton(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& parent,
		const std::string& text,
		DF2D::Data::UIAnchor anchor,
		const DF2D::Core::Vector2F& anchoredPosition,
		const DF2D::Core::Vector2F& size = { 200.0f, 56.0f });
}