#include "Blueprints/ExampleBlueprint.h"
#include "Components/ExampleComponent.h"
#include <Constants/Paths/ResourcePaths.h>
#include <Engine/ECS/Component/Rendering/SpriteRenderer.h>
#include <Engine/ECS/Component/Transform.h>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Constants;


ExampleBlueprint::ExampleBlueprint(Vector2F startPos, float phase)
{
	transform->SetWorldPosition(startPos);

	AddComponent<SpriteRenderer>(Paths::Files::WINDOW_ICON);

	motion = AddComponent<ExampleComponent>(100.0f, 2.0f, 90.0f, phase);
}

ComponentHandle<ExampleComponent> ExampleBlueprint::GetMotion() const
{
	return motion;
}