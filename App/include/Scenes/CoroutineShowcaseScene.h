#pragma once
// Must come before Scene.h, or Scene is left incomplete
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <Engine/ECS/System/Scene/Scene.h>


/**
 * @brief Shows the coroutine system: waits, every-frame loops, cancelling and coroutines that wait on each other.
 */
class CoroutineShowcaseScene : public DF2D::Engine::Scene
{
public:
	CoroutineShowcaseScene() = default;

	virtual ~CoroutineShowcaseScene() override = default;


	virtual void Enter() override;
};