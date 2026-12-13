#include "Utilities/UI/UIFactory.h"
#include <Engine/ECS/Component/UI/Image.h>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Data;


namespace UIFactory
{
	ObjectHandle<GameObject> CreateElement(const ObjectHandle<GameObject>& parent, const Vector2F& size)
	{
		auto element = GameObject::Instantiate<GameObject>();
		element->SetParent(parent);
		element->AddComponent<RectTransform>()->SetSizeDelta(size);

		return element;
	}

	ObjectHandle<GameObject> CreateElement(
		const ObjectHandle<GameObject>& parent,
		const Vector2F& position,
		const Vector2F& size)
	{
		auto element = CreateElement(parent, size);

		auto rect = element->GetComponent<RectTransform>();
		rect->SetAnchorPreset(UIAnchor::TOP_LEFT);
		rect->SetAnchoredPosition(position);

		return element;
	}

	ComponentHandle<RectTransform> CreateBox(
		const ObjectHandle<GameObject>& parent,
		const Vector2F& position,
		const Vector2F& size,
		const std::string& className)
	{
		auto box = CreateElement(parent, position, size);
		box->AddComponent<Image>();

		auto rect = box->GetComponent<RectTransform>();
		rect->AddClass(className);

		return rect;
	}

	ComponentHandle<Text> AddText(
		const ObjectHandle<GameObject>& object,
		const std::string& value,
		float fontSize,
		std::optional<Color> color,
		TextAlignment alignment)
	{
		auto text = object->AddComponent<Text>();
		text->SetText(value);
		text->SetFontSize(fontSize);
		text->SetAlignment(alignment);
		text->SetWordWrap(false);

		if (color.has_value())
		{
			text->SetColor(*color);
		}

		return text;
	}

	ComponentHandle<Text> CreateText(
		const ObjectHandle<GameObject>& parent,
		const Vector2F& size,
		const std::string& value,
		float fontSize,
		std::optional<Color> color,
		TextAlignment alignment)
	{
		return AddText(CreateElement(parent, size), value, fontSize, color, alignment);
	}

	ComponentHandle<Text> CreateParagraph(
		const ObjectHandle<GameObject>& parent,
		const Vector2F& size,
		const std::string& value,
		float fontSize,
		const Color& color)
	{
		auto text = CreateElement(parent, size)->AddComponent<Text>();
		text->SetText(value);
		text->SetFontSize(fontSize);
		text->SetColor(color);
		text->SetAlignment(TextAlignment::LEFT);

		return text;
	}

	ComponentHandle<Text> CreateLabel(
		const ObjectHandle<GameObject>& parent,
		const std::string& value,
		const Vector2F& position,
		const Vector2F& size,
		float fontSize,
		std::optional<Color> color,
		TextAlignment alignment)
	{
		return AddText(CreateElement(parent, position, size), value, fontSize, color, alignment);
	}

	ObjectHandle<ButtonBlueprint> CreateButton(
		const ObjectHandle<GameObject>& parent,
		const std::string& text,
		const Vector2F& position,
		const Vector2F& size,
		UIAnchor anchor)
	{
		auto button = GameObject::Instantiate<ButtonBlueprint>(text, anchor, position, size);
		button->SetParent(parent);

		return button;
	}
}