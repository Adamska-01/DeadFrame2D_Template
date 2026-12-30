#pragma once
#include <Core/Math/Vector2.h>
#include <Engine/ECS/Component/UI/Text.h>
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <Engine/ECS/Entity/Object/Handle/ObjectHandle.h>
#include <initializer_list>
#include <string>


/**
 * @brief Building blocks shared by the sections of the UI showcase.
 */
namespace UISectionBuilder
{
	float InnerWidth(float sectionWidth);

	/** @brief Height of a section with a heading, a description and rows of the given heights. */
	float SectionHeight(std::initializer_list<float> rowHeights);

	/** @brief A card with a heading and a description. Its children stack vertically. */
	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> CreateSection(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& parent,
		float width,
		float height,
		const std::string& heading,
		const std::string& description);

	/** @brief Cells side by side. `width` is the section's inner width. */
	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> CreateRow(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& section,
		float width,
		float height);

	/** @brief A captioned cell that stacks controls vertically. */
	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> CreateControlCell(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& row,
		const DF2D::Core::Vector2F& size,
		const std::string& caption);

	/** @brief A captioned cell with a framed area. Returns the area. */
	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> CreateDemoArea(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& row,
		const DF2D::Core::Vector2F& size,
		const std::string& caption);

	/**
	 * @brief A labelled coloured block that shows where a layout places things.
	 *
	 * @param colorClass: One of the style sheet's `tile-a` to `tile-d`.
	 */
	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> CreateTile(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& parent,
		const DF2D::Core::Vector2F& size,
		const std::string& label,
		const std::string& colorClass);

	/** @brief Text that a control updates. Returns it. */
	DF2D::Engine::ComponentHandle<DF2D::Engine::Text> CreateReadout(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& parent,
		float width,
		const std::string& value);
}