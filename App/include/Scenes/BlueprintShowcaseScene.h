#pragma once
#include <Core/Math/Vector2.h>
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <Engine/ECS/System/Scene/Scene.h>
#include <string>


/**
 * @brief Showcases GameObject blueprints: a reusable prefab-like type bundling components together,
 * as opposed to building an object's components by hand every time.
 */
class BlueprintShowcaseScene : public DF2D::Engine::Scene
{
public:
	BlueprintShowcaseScene() = default;

	virtual ~BlueprintShowcaseScene() override = default;


	virtual void Enter() override;
};