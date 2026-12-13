#pragma once
#include "Components/Settings/SettingsFormComponent.h"
#include "Components/Settings/SettingsTabsComponent.h"
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <Engine/ECS/Entity/Object/Handle/ObjectHandle.h>


namespace SettingsPagesBuilder
{
	/** @brief Builds all pages and hands them to the tabs. */
	void Build(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& contentCard,
		const DF2D::Engine::ComponentHandle<SettingsFormComponent>& form,
		const DF2D::Engine::ComponentHandle<SettingsTabsComponent>& tabs);
}