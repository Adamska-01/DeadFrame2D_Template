#pragma once
#include "Data/Menu/MenuDetails.h"
#include "Data/Menu/Showcase.h"
#include <Core/Math/Vector2.h>
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <Engine/ECS/Entity/Object/Handle/ObjectHandle.h>
#include <vector>


/** @brief The parts of the main menu that stay the same. */
namespace MenuPageBuilder
{
	void CreateBackdrop(const DF2D::Core::Vector2F& targetSize);

	/** @brief Paints every preview window up front, so switching is instant. */
	void PaintWindows(std::vector<Showcase>& showcases, const DF2D::Core::Vector2I& windowSize);

	/** @brief A few slow motes drifting up the whole screen. */
	void CreateAmbience(const DF2D::Core::Vector2F& targetSize);

	/** @brief The logo, tagline and hint. */
	void CreateHeader(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& canvasObject,
		const DF2D::Core::Vector2F& canvasSize);

	MenuDetails CreateDetails(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& canvasObject,
		const DF2D::Core::Vector2F& canvasSize);
}