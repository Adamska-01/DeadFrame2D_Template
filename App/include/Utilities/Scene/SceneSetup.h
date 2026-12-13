#pragma once
#include <Core/Math/Vector2.h>
#include <Engine/ECS/Component/Rendering/SpriteRenderer.h>
#include <Engine/ECS/Component/UI/Canvas.h>
#include <Engine/ECS/Component/UI/UINavigator.h>
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <Engine/ECS/Entity/Object/Handle/ObjectHandle.h>
#include <string>
#include <string_view>


/** @brief Setup steps shared by all scenes. */
namespace SceneSetup
{
	/** @brief Nothing renders without a camera. */
	void CreateCamera();

	/**
	 * @brief A canvas with the theme and showcase style sheets.
	 *
	 * @param styleSheet: Extra sheet for this scene. May be empty.
	 */
	DF2D::Engine::ComponentHandle<DF2D::Engine::Canvas> CreateCanvas(std::string_view styleSheet = {});

	/**
	 * @brief Canvas units to pixels.
	 *
	 * Worked out here because a new canvas does not know its scale yet.
	 */
	float GetCanvasScale(const DF2D::Engine::ComponentHandle<DF2D::Engine::Canvas>& canvas);

	DF2D::Core::Vector2F GetTargetSize();

	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> CreateObject(
		const DF2D::Core::Vector2F& position,
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& parent = {});

	/**
	 * @brief Adds a sprite drawn at exactly `size`.
	 *
	 * @param sortOffset: Draw order. Negative draws behind.
	 */
	DF2D::Engine::ComponentHandle<DF2D::Engine::SpriteRenderer> AddSprite(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& object,
		const std::string& texture,
		const DF2D::Core::Vector2I& size,
		int sortOffset = 0);

	/** @brief Turns on keyboard and controller navigation, starting at this widget. */
	void AddMenuNavigation(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& canvasObject,
		const DF2D::Engine::ComponentHandle<DF2D::Engine::IInteractableUI>& firstSelected);
}