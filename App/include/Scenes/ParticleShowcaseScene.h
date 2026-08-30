#pragma once
#include <Core/Math/Vector2.h>
#include <Engine/ECS/System/Scene/Scene.h>
#include <functional>
#include <string>


namespace DF2D::Engine
{
	class ButtonBlueprint;
	class GameObject;
}


class ParticleShowcaseScene : public DF2D::Engine::Scene
{
private:
	DF2D::Engine::ObjectHandle<DF2D::Engine::ButtonBlueprint> CreateButton(const std::string& text, const std::function<void()>& onPressedHandler, const std::function<void()>& onEnterHandler);

	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> CreateText(const std::string& text, unsigned int fontSize, const DF2D::Core::Vector2F& scale);


public:
	ParticleShowcaseScene() = default;

	virtual ~ParticleShowcaseScene() override = default;


	virtual void Enter() override;
};
