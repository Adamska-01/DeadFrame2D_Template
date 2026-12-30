#pragma once
#include <Engine/ECS/Component/UI/Dropdown.h>
#include <Engine/ECS/Component/UI/Text.h>
#include <Engine/ECS/Entity/Component/Core/GameComponent.h>
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>


/**
 * @brief Edits a dropdown's options and shows its selection and option count.
 */
class DropdownDemoComponent : public DF2D::Engine::GameComponent
{
	TYPE_INFO(DropdownDemoComponent, DF2D::Engine::GameComponent);


private:
	DF2D::Engine::ComponentHandle<DF2D::Engine::Dropdown> dropdown;

	DF2D::Engine::ComponentHandle<DF2D::Engine::Text> selectedText;

	DF2D::Engine::ComponentHandle<DF2D::Engine::Text> countText;

	/** @brief Keeps added option names unique. */
	int nextNumber = 1;


public:
	DropdownDemoComponent(
		const DF2D::Engine::ComponentHandle<DF2D::Engine::Dropdown>& dropdown,
		const DF2D::Engine::ComponentHandle<DF2D::Engine::Text>& selectedText,
		const DF2D::Engine::ComponentHandle<DF2D::Engine::Text>& countText);


	/** @brief Updates both readouts. */
	void Refresh();

	void AddOption();

	/** @brief Restores the starting options. */
	void ResetOptions();

	void ClearOptions();
};