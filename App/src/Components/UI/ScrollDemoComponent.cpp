#include "Components/UI/ScrollDemoComponent.h"
#include "Utilities/UI/UIFactory.h"
#include <Engine/ECS/Component/UI/Layout/VerticalLayoutGroup.h>
#include <string>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Data;


namespace
{
	constexpr float ITEM_HEIGHT = 36.0f;

	constexpr float ITEM_TEXT_HEIGHT = 20.0f;
}


ScrollDemoComponent::ScrollDemoComponent(
	const ObjectHandle<GameObject>& list,
	const ComponentHandle<ScrollView>& view,
	const ComponentHandle<Text>& countText,
	float itemWidth)
	: list(list),
	view(view),
	countText(countText),
	itemWidth(itemWidth)
{
	RefreshCount();
}


void ScrollDemoComponent::RefreshCount()
{
	if (countText == nullptr)
		return;

	countText->SetText("Items: " + std::to_string(items.size()));
}

void ScrollDemoComponent::AddItem()
{
	if (list == nullptr)
		return;

	auto item = UIFactory::CreateElement(list, { itemWidth, ITEM_HEIGHT });
	item->AddComponent<VerticalLayoutGroup>();
	item->GetComponent<RectTransform>()->AddClass("list-item");

	UIFactory::CreateText(item, { itemWidth, ITEM_TEXT_HEIGHT }, "Item " + std::to_string(nextNumber), 16.0f);

	++nextNumber;
	items.push_back(item);

	RefreshCount();
}

void ScrollDemoComponent::Clear()
{
	for (auto& item : items)
	{
		if (item == nullptr)
			continue;

		item->Destroy();
	}

	items.clear();

	RefreshCount();
}

void ScrollDemoComponent::ScrollToTop()
{
	if (view == nullptr)
		return;

	view->SetScrollPosition(Vector2F::Zero);
}