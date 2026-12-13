#pragma once
#include "Components/Input/InputViewCommon.h"
#include <Engine/ECS/Entity/Component/Core/GameComponent.h>
#include <Models/Input/Controls/MouseButtonCode.h>
#include <utility>
#include <vector>


/** @brief A drawing of a mouse: its buttons, the wheel, and a pad showing which way it is moving. */
class MouseViewComponent : public DF2D::Engine::GameComponent
{
	TYPE_INFO(MouseViewComponent, DF2D::Engine::GameComponent);


private:
	DF2D::Core::IInputDeviceProvider* devices = nullptr;

	std::vector<std::pair<DF2D::Models::MouseButtonCode, InputView::Lamp>> buttons;

	InputView::Lamp scrollUp;

	InputView::Lamp scrollDown;

	DF2D::Engine::ComponentHandle<DF2D::Engine::RectTransform> motionDot;

	DF2D::Core::Vector2F motion;

	/** @brief Where the dot sits at rest, and where it was last put. */
	DF2D::Core::Vector2F padCenter;

	DF2D::Core::Vector2F shownPosition;

	/** @brief How much longer a wheel arrow stays lit: a notch lasts one frame, too short to see. */
	float scrollUpTime = 0.0f;

	float scrollDownTime = 0.0f;


public:
	/** @brief Draws the mouse inside this object, centred on the given x. */
	void Build(float centerX, float top);

	virtual void Init() override;

	virtual void Update(float deltaTime) override;
};