#include "Constants/Input/PlayerNames.h"
#include "Constants/Paths/AppPaths.h"
#include "Utilities/Scene/SceneSetup.h"
#include <cmath>
#include <Core/Context/Systems/Rendering/Renderer.h>
#include <Engine/ECS/Component/Input/PlayerInput.h>
#include <Engine/ECS/Component/Rendering/Camera/Camera.h>
#include <Engine/ECS/Component/Transform.h>
#include <Engine/ECS/System/Scene/SceneManager.h>


using namespace DF2D::Core;
using namespace DF2D::Engine;


namespace SceneSetup
{
	void CreateCamera()
	{
		GameObject::Instantiate<GameObject>()->AddComponent<Camera>();
	}

	ComponentHandle<Canvas> CreateCanvas(std::string_view styleSheet)
	{
		auto canvas = GameObject::Instantiate<GameObject>()->AddComponent<Canvas>();
		canvas->LoadStyleSheet(Constants::Paths::Files::THEME_STYLESHEET);
		canvas->LoadStyleSheet(Constants::Paths::Files::EXAMPLE_STYLESHEET);

		if (!styleSheet.empty())
		{
			canvas->LoadStyleSheet(styleSheet);
		}

		return canvas;
	}

	float GetCanvasScale(const ComponentHandle<Canvas>& canvas)
	{
		auto target = GetTargetSize();
		auto reference = canvas->GetReferenceResolution();

		// The geometric mean of both axis scales, which is the canvas default
		return std::sqrt(
			(target.x / static_cast<float>(reference.x))
			* (target.y / static_cast<float>(reference.y)));
	}

	Vector2F GetTargetSize()
	{
		auto target = SceneManager::GetCoreContext().renderer->GetResolutionTarget();

		return Vector2F(static_cast<float>(target.x), static_cast<float>(target.y));
	}

	ObjectHandle<GameObject> CreateObject(const Vector2F& position, const ObjectHandle<GameObject>& parent)
	{
		auto object = GameObject::Instantiate<GameObject>();

		if (parent != nullptr)
		{
			object->SetParent(parent);
		}

		object->GetTransform()->SetWorldPosition(position);

		return object;
	}

	ComponentHandle<SpriteRenderer> AddSprite(
		const ObjectHandle<GameObject>& object,
		const std::string& texture,
		const Vector2I& size,
		int sortOffset)
	{
		auto sprite = object->AddComponent<SpriteRenderer>(texture);
		sprite->SetDrawSize(size);
		sprite->SetSortOrder(sprite->GetSortOrder() + sortOffset);

		return sprite;
	}

	void AddMenuNavigation(
		const ObjectHandle<GameObject>& canvasObject,
		const ComponentHandle<IInteractableUI>& firstSelected)
	{
		canvasObject->AddComponent<PlayerInput>(std::string(Constants::PlayerNames::PLAYER_ONE));

		auto navigator = canvasObject->AddComponent<UINavigator>();

		if (firstSelected != nullptr)
		{
			navigator->SetFirstSelected(firstSelected);
		}
	}
}