#pragma once
#include <Core/Math/Vector2.h>
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <Engine/ECS/Entity/Object/Handle/ObjectHandle.h>
#include <Engine/ECS/System/Scene/Scene.h>


/**
 * @brief An input playground: something to drive and draw with, above live drawings of the devices.
 *
 * The scene only lays things out. Each part is a component under Components/Input that reads the
 * engine's input system for itself.
 */
class InputShowcaseScene : public DF2D::Engine::Scene
{
private:
	/** @brief Paints the playground's floor behind everything. */
	void CreateFloor(const DF2D::Core::Vector2F& targetSize, float uiScale);

	void CreateHeader(const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& canvasObject, float canvasWidth);


public:
	InputShowcaseScene() = default;

	virtual ~InputShowcaseScene() override = default;


	virtual void Enter() override;
};
