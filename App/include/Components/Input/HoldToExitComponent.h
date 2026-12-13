#pragma once
#include "Components/Input/InputViewCommon.h"
#include <Engine/ECS/Component/UI/Button.h>
#include <Engine/ECS/Entity/Component/Core/GameComponent.h>


/**
 * @brief Leaves the Input showcase when Escape or the controller's B button is held.
 *
 * A tap must not leave: every key and button on this screen is there to be tried. The Back button is
 * kept out of keyboard focus for the same reason, so Tab followed by Enter cannot trigger it.
 */
class HoldToExitComponent : public DF2D::Engine::GameComponent
{
	TYPE_INFO(HoldToExitComponent, DF2D::Engine::GameComponent);


private:
	DF2D::Core::IInputDeviceProvider* devices = nullptr;

	DF2D::Engine::ComponentHandle<DF2D::Engine::Button> backButton;

	DF2D::Engine::ComponentHandle<DF2D::Engine::RectTransform> fill;

	float fillWidth;

	float held = 0.0f;

	bool hasLeftFocusOrder = false;


public:
	HoldToExitComponent(
		const DF2D::Engine::ComponentHandle<DF2D::Engine::Button>& backButton,
		const DF2D::Engine::ComponentHandle<DF2D::Engine::RectTransform>& fill,
		float fillWidth);


	virtual void Init() override;

	virtual void Update(float deltaTime) override;
};