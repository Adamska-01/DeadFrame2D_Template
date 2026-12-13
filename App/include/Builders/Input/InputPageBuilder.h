#pragma once
#include <Core/Math/Vector2.h>
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <Engine/ECS/Entity/Object/Handle/ObjectHandle.h>


/** @brief The fixed parts of the Input showcase. */
namespace InputPageBuilder
{
	void CreateFloor(const DF2D::Core::Vector2F& targetSize, float uiScale);

	/** @brief The title and Back button. Holding Escape or B also goes back. */
	void CreateHeader(const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& canvasObject, float canvasWidth);

	void CreateDevicePanels(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& canvasObject,
		const DF2D::Core::Vector2F& pageTopLeft);
}