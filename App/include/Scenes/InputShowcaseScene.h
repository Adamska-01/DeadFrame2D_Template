#pragma once
// Must come before Scene.h, or Scene is left incomplete
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <Engine/ECS/System/Scene/Scene.h>


/**
 * @brief A playground for input, above live drawings of the devices.
 *
 * Each part is its own component. The scene only places them.
 */
class InputShowcaseScene : public DF2D::Engine::Scene
{
public:
	InputShowcaseScene() = default;

	virtual ~InputShowcaseScene() override = default;


	virtual void Enter() override;
};