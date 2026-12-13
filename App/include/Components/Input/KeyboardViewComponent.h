#pragma once
#include "Components/Input/InputViewCommon.h"
#include <Engine/ECS/Entity/Component/Core/GameComponent.h>
#include <Models/Input/Controls/KeyboardKeyCode.h>
#include <utility>
#include <vector>


/** @brief A drawing of a keyboard whose keys light up as the real ones are pressed. */
class KeyboardViewComponent : public DF2D::Engine::GameComponent
{
	TYPE_INFO(KeyboardViewComponent, DF2D::Engine::GameComponent);


private:
	DF2D::Core::IInputDeviceProvider* devices = nullptr;

	std::vector<std::pair<DF2D::Models::KeyboardKeyCode, InputView::Lamp>> keys;


public:
	/** @brief Draws the keys inside this object, starting at the given point. */
	void Build(const DF2D::Core::Vector2F& origin);

	virtual void Init() override;

	virtual void Update(float deltaTime) override;
};