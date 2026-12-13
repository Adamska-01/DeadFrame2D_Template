#pragma once
#include "Components/Settings/SettingsFormComponent.h"
#include "Components/Settings/SettingsTabsComponent.h"
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <Engine/ECS/Entity/Object/Handle/ObjectHandle.h>
#include <Engine/ECS/System/Scene/Scene.h>


/**
 * @brief The options menu.
 *
 * Categories on the left, their settings on the right, status and buttons below.
 * Changes apply on Save.
 */
class SettingsScene : public DF2D::Engine::Scene
{
private:
	/** @brief Title, body and footer, centred as one block. */
	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> CreateShell(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& canvasObject);

	/** @brief Categories on the left, the selected one's settings on the right. */
	void CreateBody(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& shell,
		const DF2D::Engine::ComponentHandle<SettingsFormComponent>& form,
		const DF2D::Engine::ComponentHandle<SettingsTabsComponent>& tabs);

	/** @brief The status on the left, the actions on the right. */
	void CreateFooter(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& shell,
		const DF2D::Engine::ComponentHandle<SettingsFormComponent>& form,
		bool hasSaveFile);


public:
	SettingsScene() = default;

	virtual ~SettingsScene() override = default;


	virtual void Enter() override;
};