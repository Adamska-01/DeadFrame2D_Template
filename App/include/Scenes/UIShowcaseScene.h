#pragma once
// Must come before Scene.h, or Scene is left incomplete
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <Engine/ECS/System/Scene/Scene.h>


/**
 * @brief Shows the UI system: layout groups, scroll views, input fields, dropdowns and basic controls.
 */
class UIShowcaseScene : public DF2D::Engine::Scene
{
public:
	UIShowcaseScene() = default;

	virtual ~UIShowcaseScene() override = default;


	virtual void Enter() override;
};