#pragma once
#include <Engine/ECS/Component/UI/Text.h>
#include <Engine/ECS/Entity/Component/Core/GameComponent.h>
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>


namespace DF2D::Core
{
	class CoroutineScheduler;
	class ITimeProvider;
}


/** @brief Updates the live numbers in the sidebar. */
class CoroutineStatsComponent : public DF2D::Engine::GameComponent
{
	TYPE_INFO(CoroutineStatsComponent, DF2D::Engine::GameComponent);


private:
	DF2D::Core::CoroutineScheduler* scheduler = nullptr;

	DF2D::Core::ITimeProvider* frameTimer = nullptr;

	DF2D::Engine::ComponentHandle<DF2D::Engine::Text> tasksText;

	DF2D::Engine::ComponentHandle<DF2D::Engine::Text> timeScaleText;


public:
	CoroutineStatsComponent(
		const DF2D::Engine::ComponentHandle<DF2D::Engine::Text>& tasksText,
		const DF2D::Engine::ComponentHandle<DF2D::Engine::Text>& timeScaleText);


	virtual void Init() override;

	virtual void Update(float deltaTime) override;
};
