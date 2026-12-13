#pragma once
#include "Data/Settings/SettingsTab.h"
#include <array>
#include <Engine/ECS/Component/UI/Button.h>
#include <Engine/ECS/Entity/Component/Core/GameComponent.h>
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>
#include <Engine/ECS/Entity/Object/Handle/ObjectHandle.h>


/**
 * @brief Shows one settings page at a time.
 *
 * All pages are built up front. Tabs only show or hide them.
 */
class SettingsTabsComponent : public DF2D::Engine::GameComponent
{
	TYPE_INFO(SettingsTabsComponent, DF2D::Engine::GameComponent);


private:
	static constexpr size_t TAB_COUNT = static_cast<size_t>(SettingsTab::COUNT);


	std::array<DF2D::Engine::ComponentHandle<DF2D::Engine::Button>, TAB_COUNT> buttons;

	std::array<DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>, TAB_COUNT> pages;

	/** @brief The first tab is selected in Update, once the pages are ready. */
	bool hasSelectedFirstTab = false;


public:
	virtual void Update(float deltaTime) override;


	void SetButton(SettingsTab tab, const DF2D::Engine::ComponentHandle<DF2D::Engine::Button>& button);

	void SetPage(SettingsTab tab, const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& page);

	DF2D::Engine::ComponentHandle<DF2D::Engine::Button> GetButton(SettingsTab tab) const;

	/** @brief Shows the page for `tab` and highlights its button. */
	void Select(SettingsTab tab);
};