#pragma once
#include <Core/Math/Color.h>
#include <Core/Math/Vector2.h>
#include <Data/Components/UI/Layout/UIAnchor.h>
#include <Engine/Blueprints/UI/ButtonBlueprint.h>
#include <Engine/ECS/Component/UI/RectTransform.h>
#include <Engine/ECS/Component/UI/Text.h>
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <Engine/ECS/Entity/Object/Handle/ObjectHandle.h>
#include <optional>
#include <string>


/**
 * @brief Creates the UI objects the screens are made of.
 *
 * "Element" and "Text" are placed by a layout group. "Box", "Label" and "Button" are placed from
 * their parent's top-left corner.
 */
namespace UIFactory
{
	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> CreateElement(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& parent,
		const DF2D::Core::Vector2F& size);

	/** @brief An element placed from its parent's top-left corner. */
	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> CreateElement(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& parent,
		const DF2D::Core::Vector2F& position,
		const DF2D::Core::Vector2F& size);

	/** @brief A styled rectangle. */
	DF2D::Engine::ComponentHandle<DF2D::Engine::RectTransform> CreateBox(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& parent,
		const DF2D::Core::Vector2F& position,
		const DF2D::Core::Vector2F& size,
		const std::string& className);

	/**
	 * @brief Adds one line of text to an object.
	 *
	 * @param color: Leave empty to use the style sheet's.
	 */
	DF2D::Engine::ComponentHandle<DF2D::Engine::Text> AddText(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& object,
		const std::string& value,
		float fontSize,
		std::optional<DF2D::Core::Color> color = std::nullopt,
		DF2D::Data::TextAlignment alignment = DF2D::Data::TextAlignment::LEFT);

	DF2D::Engine::ComponentHandle<DF2D::Engine::Text> CreateText(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& parent,
		const DF2D::Core::Vector2F& size,
		const std::string& value,
		float fontSize,
		std::optional<DF2D::Core::Color> color = std::nullopt,
		DF2D::Data::TextAlignment alignment = DF2D::Data::TextAlignment::LEFT);

	/** @brief Text that wraps onto more lines. */
	DF2D::Engine::ComponentHandle<DF2D::Engine::Text> CreateParagraph(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& parent,
		const DF2D::Core::Vector2F& size,
		const std::string& value,
		float fontSize,
		const DF2D::Core::Color& color);

	DF2D::Engine::ComponentHandle<DF2D::Engine::Text> CreateLabel(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& parent,
		const std::string& value,
		const DF2D::Core::Vector2F& position,
		const DF2D::Core::Vector2F& size,
		float fontSize,
		std::optional<DF2D::Core::Color> color = std::nullopt,
		DF2D::Data::TextAlignment alignment = DF2D::Data::TextAlignment::CENTER);

	DF2D::Engine::ObjectHandle<DF2D::Engine::ButtonBlueprint> CreateButton(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& parent,
		const std::string& text,
		const DF2D::Core::Vector2F& position,
		const DF2D::Core::Vector2F& size,
		DF2D::Data::UIAnchor anchor = DF2D::Data::UIAnchor::TOP_LEFT);
}