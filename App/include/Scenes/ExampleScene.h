#pragma once
#include "Data/Menu/MenuDetails.h"
#include "Data/Menu/PreviewArea.h"
#include "Data/Menu/Showcase.h"
#include <Core/Math/Vector2.h>
#include <Engine/ECS/Component/UI/Button.h>
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <Engine/ECS/Entity/Object/Handle/ObjectHandle.h>
#include <Engine/ECS/System/Scene/Scene.h>
#include <vector>


/**
 * @brief The main menu: a list of showcases next to a live preview.
 *
 * To add a showcase, create it under Showcases/ and list it in CreateShowcases().
 */
class ExampleScene : public DF2D::Engine::Scene
{
private:
	std::vector<Showcase> showcases;

	std::vector<DF2D::Engine::ComponentHandle<DF2D::Engine::Button>> rows;

	MenuDetails details;

	/** @brief Parent of the preview, so destroying it clears the window. */
	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> previewRoot;

	Showcase::PreviewUpdate previewUpdate;

	PreviewArea previewArea;

	int selected = -1;

	int lastHovered = -1;

	int lastFocused = -1;


	void CreateShowcases();

	/** @brief Resets engine settings the last scene may have changed. */
	void ResetEngineState();

	/** @brief The showcase buttons, then Settings and Quit. */
	void CreateMenu(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& canvasObject,
		const DF2D::Core::Vector2F& topLeft);

	/** @brief Shows a showcase's preview and description. */
	void Select(int index);

	/** @brief Selects whatever the pointer or focus last moved to. */
	void UpdateSelection();


public:
	ExampleScene() = default;

	virtual ~ExampleScene() override = default;


	virtual void Enter() override;

	virtual void Update(float deltaTime) override;
};