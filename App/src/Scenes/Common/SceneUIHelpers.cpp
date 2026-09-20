#include "Scenes/Common/SceneUIHelpers.h"
#include <Constants/CommonColors.h>
#include <Engine/ECS/Component/UI/Button.h>
#include <Engine/ECS/Component/UI/RectTransform.h>
#include <Engine/ECS/Component/UI/Text.h>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Data;
using namespace DF2D::Constants;


namespace SceneUIHelpers
{
	ObjectHandle<GameObject> CreateText(
		const ObjectHandle<GameObject>& parent,
		const std::string& text,
		float fontSize,
		const Color& color,
		UIAnchor anchor,
		const Vector2F& anchoredPosition,
		const Vector2F& size)
	{
		auto textObject = GameObject::Instantiate<GameObject>();
		textObject->SetParent(parent);

		auto rectTransform = textObject->AddComponent<RectTransform>();
		rectTransform->SetAnchorPreset(anchor);
		rectTransform->SetAnchoredPosition(anchoredPosition);
		rectTransform->SetSizeDelta(size);

		auto textComponent = textObject->AddComponent<Text>();
		textComponent->SetText(text);
		textComponent->SetFontSize(fontSize);
		textComponent->SetColor(color);
		textComponent->SetAlignment(TextAlignment::CENTER);

		return textObject;
	}

	ObjectHandle<GameObject> CreateLabel(
		const ObjectHandle<GameObject>& canvas,
		const std::string& text,
		float fontSize,
		const Vector2F& anchor,
		float width)
	{
		auto labelObject = GameObject::Instantiate<GameObject>();
		labelObject->SetParent(canvas);

		// Use a point anchor and centered pivot to keep the label centered on the normalized position.
		auto rectTransform = labelObject->AddComponent<RectTransform>();
		rectTransform->SetAnchorMin(anchor);
		rectTransform->SetAnchorMax(anchor);
		rectTransform->SetPivot({ 0.5f, 0.5f });
		rectTransform->SetSizeDelta({ width, fontSize * 1.6f });

		auto textComponent = labelObject->AddComponent<Text>();
		textComponent->SetText(text);
		textComponent->SetFontSize(fontSize);
		textComponent->SetColor(CommonColors::WHITE);
		textComponent->SetAlignment(TextAlignment::CENTER);

		return labelObject;
	}

	ObjectHandle<GameObject> CreateButton(
		const ObjectHandle<GameObject>& parent,
		const std::string& text,
		UIAnchor anchor,
		const Vector2F& anchoredPosition,
		const Vector2F& size)
	{
		auto buttonObject = GameObject::Instantiate<GameObject>();
		buttonObject->SetParent(parent);

		auto rectTransform = buttonObject->AddComponent<RectTransform>();
		rectTransform->SetAnchorPreset(anchor);
		rectTransform->SetAnchoredPosition(anchoredPosition);
		rectTransform->SetSizeDelta(size);

		buttonObject->AddComponent<Button>()->SetText(text);

		return buttonObject;
	}
}