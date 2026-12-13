#pragma once
#include "Data/Menu/PreviewArea.h"
#include <Core/Math/Color.h>
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <Engine/ECS/Entity/Object/Handle/ObjectHandle.h>
#include <functional>
#include <string>


/** @brief A scene the menu can open. */
struct Showcase
{
	/** @brief Runs every frame while the preview shows. May be empty. */
	using PreviewUpdate = std::function<void(float deltaTime)>;


	std::string name;

	std::string description;

	std::function<void()> open;

	/** @brief Creates the preview under root. Empty if there is none. */
	std::function<PreviewUpdate(const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& root, const PreviewArea& area)> preview;

	/** @brief Colours the window behind the preview, pixel by pixel. Empty for a plain one. */
	std::function<DF2D::Core::Color(int x, int y, int width, int height)> paint;

	/** @brief The texture the menu makes from paint. */
	std::string windowTexture;
};