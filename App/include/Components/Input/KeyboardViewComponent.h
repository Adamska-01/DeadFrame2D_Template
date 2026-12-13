#pragma once
#include "Utilities/UI/Lamp.h"
#include <Core/Math/Vector2.h>
#include <Engine/ECS/Entity/Component/Core/GameComponent.h>
#include <Models/Input/Controls/KeyboardKeyCode.h>
#include <utility>
#include <vector>


namespace DF2D::Core
{
	class IInputDeviceProvider;
}


/** @brief An on-screen keyboard that lights up as you type. */
class KeyboardViewComponent : public DF2D::Engine::GameComponent
{
	TYPE_INFO(KeyboardViewComponent, DF2D::Engine::GameComponent);


private:
	DF2D::Core::IInputDeviceProvider* devices = nullptr;

	std::vector<std::pair<DF2D::Models::KeyboardKeyCode, Lamp>> keys;


public:
	virtual void Init() override;

	virtual void Update(float deltaTime) override;


	void Build(const DF2D::Core::Vector2F& origin);
};