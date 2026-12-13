#pragma once
#include "Blueprints/SwingStationBlueprint.h"
#include "Data/Blueprints/SheetLayout.h"
#include <Engine/ECS/Component/UI/Canvas.h>
#include <Engine/ECS/Component/UI/Text.h>
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <Engine/ECS/Entity/Object/Handle/ObjectHandle.h>
#include <vector>


/** @brief The drafting sheet the blueprint instances stand on. */
namespace BlueprintSheetBuilder
{
	/** @brief Places the sheet in the space left of the sidebar. */
	SheetLayout LayOut(const DF2D::Engine::ComponentHandle<DF2D::Engine::Canvas>& canvas);

	/** @brief Draws the gridded sheet. */
	void CreateSheet(const SheetLayout& sheet);

	/** @brief Adds the heading and footnote. Returns the text showing the instance count. */
	DF2D::Engine::ComponentHandle<DF2D::Engine::Text> CreateCaptions(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& canvasObject,
		const SheetLayout& sheet);

	/** @brief Creates every station up front. The scene places them. */
	std::vector<DF2D::Engine::ObjectHandle<SwingStationBlueprint>> CreateStations(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& canvasObject,
		const SheetLayout& sheet);
}