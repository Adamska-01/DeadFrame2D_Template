#pragma once
#include <Core/Math/Color.h>
#include <Core/Math/Vector2.h>
#include <Data/Components/UI/Layout/UIAnchor.h>
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <Engine/ECS/System/Scene/Scene.h>
#include <string>


/**
 * @brief The template's main menu: a title and a list of buttons, each loading one scene that
 * showcases a different part of the engine.
 */
class ExampleScene : public DF2D::Engine::Scene
{
private:
	/** @brief Spawns a menu button, sized to fill its row under the menu's VerticalLayoutGroup. */
	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> CreateMenuButton(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& parent,
		const std::string& text);


public:
	ExampleScene() = default;

	virtual ~ExampleScene() override = default;


	virtual void Enter() override;
};