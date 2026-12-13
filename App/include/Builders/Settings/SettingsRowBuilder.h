#pragma once
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <Engine/ECS/Entity/Object/Handle/ObjectHandle.h>
#include <string>


/** @brief Building blocks of a settings page. */
namespace SettingsRowBuilder
{
	/** @brief A ruled heading that starts a group of settings. */
	void CreateHeading(const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& page, const std::string& heading);

	/** @brief Muted explanatory text. */
	void CreateNote(const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& page, const std::string& message);

	/**
	 * @brief A name and short description, with room for a control.
	 * Add the control as a child of the returned row.
	 */
	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> CreateRow(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& page,
		const std::string& label,
		const std::string& description);
}