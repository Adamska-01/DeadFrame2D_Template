#pragma once
// Must come before Scene.h, or Scene is left incomplete
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <Engine/ECS/System/Scene/Scene.h>


/**
 * @brief Shows reusable GameObject blueprints.
 *
 * Instances stand on a sheet, each with a guide showing how far it swings. A sidebar controls them.
 */
class BlueprintShowcaseScene : public DF2D::Engine::Scene
{
public:
	BlueprintShowcaseScene() = default;

	virtual ~BlueprintShowcaseScene() override = default;


	virtual void Enter() override;
};