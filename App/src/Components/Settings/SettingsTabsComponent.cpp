#include "Components/Settings/SettingsTabsComponent.h"
#include <Data/Systems/UI/UIStyleProperty.h>
#include <Engine/ECS/Component/UI/RectTransform.h>
#include <Engine/ECS/Entity/Object/Core/GameObject.h>


using namespace DF2D::Engine;
using namespace DF2D::Data;


void SettingsTabsComponent::Update(float deltaTime)
{
	if (hasSelectedFirstTab)
		return;

	hasSelectedFirstTab = true;

	Select(SettingsTab::LANGUAGE);
}

void SettingsTabsComponent::SetButton(SettingsTab tab, const ComponentHandle<Button>& button)
{
	buttons[static_cast<size_t>(tab)] = button;
}

void SettingsTabsComponent::SetPage(SettingsTab tab, const ObjectHandle<GameObject>& page)
{
	pages[static_cast<size_t>(tab)] = page;
}

ComponentHandle<Button> SettingsTabsComponent::GetButton(SettingsTab tab) const
{
	return buttons[static_cast<size_t>(tab)];
}

void SettingsTabsComponent::Select(SettingsTab tab)
{
	for (size_t i = 0; i < TAB_COUNT; ++i)
	{
		auto isSelected = static_cast<SettingsTab>(i) == tab;

		if (buttons[i])
		{
			buttons[i]->SetClass("tab-active", isSelected);
		}

		// Not a style class: the layout group's inline `display` would override it.
		// "flex" keeps the row spacing.
		if (pages[i])
		{
			pages[i]->GetComponent<RectTransform>()->SetStyleProperty(UIStyleProperty::DISPLAY, isSelected ? "flex" : "none");
		}
	}
}