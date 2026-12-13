#pragma once
#include "Components/ExampleComponent.h"
#include "Data/Blueprints/SwingGuideParts.h"
#include <Core/Math/Vector2.h>
#include <Engine/ECS/Entity/Component/Core/GameComponent.h>
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>
#include <Engine/ECS/Entity/Object/Handle/ObjectHandle.h>


/**
 * @brief Draws how far an ExampleComponent swings: a rail, two end caps and two labels.
 *
 * It reads the distance from the component, so it stays right when a control changes it.
 */
class SwingGuideComponent : public DF2D::Engine::GameComponent
{
	TYPE_INFO(SwingGuideComponent, DF2D::Engine::GameComponent);


private:
	DF2D::Engine::ComponentHandle<ExampleComponent> target;

	SwingGuideParts parts;

	/** @brief Half the render target, used to turn world positions into screen ones. */
	DF2D::Core::Vector2F screenCenter;

	/** @brief Canvas units to pixels. */
	float uiScale;

	/** @brief The values last drawn, so it only redraws on a change. */
	DF2D::Core::Vector2F drawnPosition;

	float drawnReach = -1.0f;


	void Redraw(const DF2D::Core::Vector2F& position, float reach);


protected:
	/** @brief The labels are on the canvas, so they have to be moved separately. */
	virtual void OnGameObjectActiveStateChangedHandler(const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& obj, bool isActive) override;


public:
	SwingGuideComponent(
		const DF2D::Engine::ComponentHandle<ExampleComponent>& target,
		const SwingGuideParts& parts,
		const DF2D::Core::Vector2F& screenCenter,
		float uiScale);

	virtual ~SwingGuideComponent() override = default;


	virtual void Update(float deltaTime) override;
};