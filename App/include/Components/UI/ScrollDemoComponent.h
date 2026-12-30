#pragma once
#include <Engine/ECS/Component/UI/ScrollView.h>
#include <Engine/ECS/Component/UI/Text.h>
#include <Engine/ECS/Entity/Component/Core/GameComponent.h>
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <Engine/ECS/Entity/Object/Handle/ObjectHandle.h>
#include <vector>


/**
 * @brief Adds and clears the items of a scroll view's list.
 */
class ScrollDemoComponent : public DF2D::Engine::GameComponent
{
	TYPE_INFO(ScrollDemoComponent, DF2D::Engine::GameComponent);


private:
	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> list;

	DF2D::Engine::ComponentHandle<DF2D::Engine::ScrollView> view;

	DF2D::Engine::ComponentHandle<DF2D::Engine::Text> countText;

	float itemWidth;

	std::vector<DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>> items;

	/** @brief Keeps item names unique. */
	int nextNumber = 1;


	void RefreshCount();


public:
	ScrollDemoComponent(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& list,
		const DF2D::Engine::ComponentHandle<DF2D::Engine::ScrollView>& view,
		const DF2D::Engine::ComponentHandle<DF2D::Engine::Text>& countText,
		float itemWidth);


	void AddItem();

	void Clear();

	void ScrollToTop();
};