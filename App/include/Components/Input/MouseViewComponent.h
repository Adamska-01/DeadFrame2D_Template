#pragma once
#include "Utilities/UI/Lamp.h"
#include <Core/Math/Vector2.h>
#include <Engine/ECS/Component/UI/RectTransform.h>
#include <Engine/ECS/Entity/Component/Core/GameComponent.h>
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>
#include <Models/Input/Controls/MouseButtonCode.h>
#include <utility>
#include <vector>


namespace DF2D::Core
{
	class IInputDeviceProvider;

	class MouseInputDevice;
}


/** @brief An on-screen mouse showing its buttons, wheel and movement. */
class MouseViewComponent : public DF2D::Engine::GameComponent
{
	TYPE_INFO(MouseViewComponent, DF2D::Engine::GameComponent);


private:
	DF2D::Core::IInputDeviceProvider* devices = nullptr;

	std::vector<std::pair<DF2D::Models::MouseButtonCode, Lamp>> buttons;

	Lamp scrollUp;

	Lamp scrollDown;

	DF2D::Engine::ComponentHandle<DF2D::Engine::RectTransform> motionDot;

	DF2D::Core::Vector2F motion;

	/** @brief The movement dot's centre and current position. */
	DF2D::Core::Vector2F padCenter;

	DF2D::Core::Vector2F shownPosition;

	/** @brief Time left to show a wheel arrow. A scroll lasts one frame, too short to see. */
	float scrollUpTime = 0.0f;

	float scrollDownTime = 0.0f;


	void BuildButtons(float centerX, float top);

	void BuildMotionPad(float centerX, float top);

	void UpdateWheel(const DF2D::Core::MouseInputDevice& mouse, float deltaTime);

	void UpdateMotion(const DF2D::Core::MouseInputDevice& mouse, float deltaTime);


public:
	virtual void Init() override;

	virtual void Update(float deltaTime) override;


	void Build(float centerX, float top);
};