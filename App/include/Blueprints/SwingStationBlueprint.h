#pragma once
#include "Blueprints/ExampleBlueprint.h"
#include <Core/Math/Vector2.h>
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <Engine/ECS/Entity/Object/Handle/ObjectHandle.h>
#include <string>


/**
 * @brief One place on the Blueprint scene's sheet: an ExampleBlueprint together with its swing guide.
 *
 * @code
 * SwingStationBlueprint   (SwingGuideComponent)
 * |-- rail                (SpriteRenderer)
 * |-- top cap             (SpriteRenderer)
 * |-- bottom cap          (SpriteRenderer)
 * `-- ExampleBlueprint    (SpriteRenderer, ExampleComponent)
 * @endcode
 *
 * Moving or hiding the station moves or hides all of it. Its two labels are UI, so they belong to the
 * canvas instead and are kept in step by the guide.
 */
class SwingStationBlueprint : public DF2D::Engine::GameObject
{
private:
	DF2D::Engine::ObjectHandle<ExampleBlueprint> instance;


public:
	SwingStationBlueprint(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& canvasObject,
		const std::string& title,
		float phase,
		float uiScale);


	DF2D::Engine::ObjectHandle<ExampleBlueprint> GetInstance() const;
};