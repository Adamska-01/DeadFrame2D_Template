#pragma once
#include <Data/Components/UI/Layout/LayoutPadding.h>
#include <Engine/ECS/Component/UI/Dropdown.h>
#include <Engine/ECS/Component/UI/Toggle.h>
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <Engine/ECS/Entity/Object/Handle/ObjectHandle.h>
#include <functional>
#include <string>
#include <vector>


/**
 * @brief Building blocks of a showcase sidebar.
 *
 * `labelWidth` sets the column where every control starts.
 */
namespace SidebarBuilder
{
	/** @brief The card on the right. Its children stack from top to bottom. */
	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> CreateSidebar(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& canvasObject,
		float height,
		const DF2D::Data::LayoutPadding& padding);

	/** @brief The title and description at the top. */
	void CreateHeader(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& sidebar,
		const std::string& title,
		const std::string& description);

	/** @brief A gap and a heading that start a new group. */
	void CreateSection(const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& parent, const std::string& heading);

	/** @brief A labelled row. Add the control as its child. */
	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> CreateRow(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& parent,
		const std::string& label,
		float labelWidth);

	/** @brief A slider row. `apply` also runs once with the starting value. */
	void CreateSliderRow(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& parent,
		const std::string& label,
		float labelWidth,
		float minValue,
		float maxValue,
		float initialValue,
		const std::string& suffix,
		const std::function<void(float)>& apply);

	/** @brief A toggle row. `apply` also runs once with the starting state. */
	void CreateToggleRow(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& parent,
		const std::string& label,
		float labelWidth,
		bool initialValue,
		const std::function<void(bool)>& apply);

	/** @brief A dropdown row. Unlike the others, `apply` only runs when the selection changes. */
	DF2D::Engine::ComponentHandle<DF2D::Engine::Dropdown> CreateDropdownRow(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& parent,
		const std::string& label,
		float labelWidth,
		const std::vector<std::string>& options,
		int selectedIndex,
		const std::function<void(int)>& apply);
}