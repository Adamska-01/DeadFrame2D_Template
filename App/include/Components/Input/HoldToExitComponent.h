#pragma once
#include <Engine/ECS/Component/UI/Button.h>
#include <Engine/ECS/Component/UI/RectTransform.h>
#include <Engine/ECS/Entity/Component/Core/GameComponent.h>
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>


namespace DF2D::Core
{
	class IInputDeviceProvider;
}


/**
 * @brief Goes back when Escape or B is held.
 *
 * A tap is not enough, because every key here is meant to be tried. The Back button cannot take
 * keyboard focus for the same reason.
 */
class HoldToExitComponent : public DF2D::Engine::GameComponent
{
	TYPE_INFO(HoldToExitComponent, DF2D::Engine::GameComponent);


private:
	DF2D::Core::IInputDeviceProvider* devices = nullptr;

	DF2D::Engine::ComponentHandle<DF2D::Engine::Button> backButton;

	DF2D::Engine::ComponentHandle<DF2D::Engine::RectTransform> fill;

	float fillWidth;

	float heldTime = 0.0f;

	bool hasLeftFocusOrder = false;


public:
	HoldToExitComponent(
		const DF2D::Engine::ComponentHandle<DF2D::Engine::Button>& backButton,
		const DF2D::Engine::ComponentHandle<DF2D::Engine::RectTransform>& fill,
		float fillWidth);


	virtual void Init() override;

	virtual void Update(float deltaTime) override;
};