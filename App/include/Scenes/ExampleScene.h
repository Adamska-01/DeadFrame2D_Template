#pragma once
#include <Engine/ECS/System/Scene/Scene.h>
#include <functional>
#include <memory>
#include <string>


namespace DF2D::Engine
{
	class ButtonBlueprint;
	class GameObject;
}


class ExampleScene : public DF2D::Engine::Scene
{
private:
	DF2D::Engine::ObjectHandle<DF2D::Engine::ButtonBlueprint> CreateButton(const std::string& text, const std::function<void()>& onPressedHandler, const std::function<void()>& onEnterHandler);

	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> CreateText(const std::string& text);


public:
	ExampleScene() = default;

	virtual ~ExampleScene() override = default;


	virtual void Enter() override;
};