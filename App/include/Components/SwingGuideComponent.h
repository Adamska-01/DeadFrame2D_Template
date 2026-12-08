#pragma once
#include "Components/ExampleComponent.h"
#include <Core/Math/Vector2.h>
#include <Engine/ECS/Component/Rendering/SpriteRenderer.h>
#include <Engine/ECS/Component/UI/RectTransform.h>
#include <Engine/ECS/Entity/Component/Core/GameComponent.h>
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>
#include <Engine/ECS/Entity/Object/Handle/ObjectHandle.h>


/**
 * @brief Draws how far an ExampleComponent swings: a rail, a cap at each end and two labels.
 *
 * It only observes. The amplitude is read from the component being measured, so the guide is right
 * whoever changed it.
 */
class SwingGuideComponent : public DF2D::Engine::GameComponent
{
	TYPE_INFO(SwingGuideComponent, DF2D::Engine::GameComponent);


public:
	/** @brief The objects the guide arranges. All are built by whoever adds the component. */
	struct Parts
	{
		DF2D::Engine::ComponentHandle<DF2D::Engine::SpriteRenderer> rail;

		DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> topCap;

		DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> bottomCap;

		DF2D::Engine::ComponentHandle<DF2D::Engine::RectTransform> title;

		DF2D::Engine::ComponentHandle<DF2D::Engine::RectTransform> subtitle;
	};


private:
	DF2D::Engine::ComponentHandle<ExampleComponent> target;

	Parts parts;

	/** @brief Half the render target: what separates world coordinates from screen ones. */
	DF2D::Core::Vector2F screenCenter;

	/** @brief Canvas units to render-target pixels. */
	float uiScale;

	/** @brief What the guide was last drawn for, so it is only redrawn when something moved. */
	DF2D::Core::Vector2F drawnPosition;

	float drawnReach = -1.0f;


	void Redraw(const DF2D::Core::Vector2F& position, float reach);


protected:
	/** @brief The labels live on the canvas rather than under this object, so they are told here. */
	virtual void OnGameObjectActiveStateChangedHandler(const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& obj, bool isActive) override;


public:
	SwingGuideComponent(
		const DF2D::Engine::ComponentHandle<ExampleComponent>& target,
		const Parts& parts,
		const DF2D::Core::Vector2F& screenCenter,
		float uiScale);

	virtual ~SwingGuideComponent() override = default;


	virtual void Update(float deltaTime) override;
};
