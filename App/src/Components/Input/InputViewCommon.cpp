#include "Components/Input/InputViewCommon.h"
#include <Core/Context/Systems/Input/Devices/Abstractions/IInputDeviceProvider.h>
#include <Core/Context/Systems/Input/Input.h>
#include <Engine/ECS/Component/UI/Image.h>
#include <Engine/ECS/System/Scene/SceneManager.h>
#include <Utilities/Debugging/Guards.h>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Data;
using namespace DF2D::Models;
using namespace DF2D::Utilities;


namespace InputView
{
	ComponentHandle<RectTransform> CreateBox(
		const ObjectHandle<GameObject>& parent,
		const Vector2F& position,
		const Vector2F& size,
		const std::string& className)
	{
		auto boxObject = GameObject::Instantiate<GameObject>();
		boxObject->SetParent(parent);

		auto rect = boxObject->AddComponent<RectTransform>();
		rect->SetAnchorPreset(UIAnchor::TOP_LEFT);
		rect->SetAnchoredPosition(position);
		rect->SetSizeDelta(size);
		rect->AddClass(className);

		boxObject->AddComponent<Image>();

		return rect;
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
		auto labelObject = GameObject::Instantiate<GameObject>();
		labelObject->SetParent(parent);

		auto rect = labelObject->AddComponent<RectTransform>();
		rect->SetAnchorPreset(UIAnchor::TOP_LEFT);
		rect->SetAnchoredPosition(position);
		rect->SetSizeDelta(size);

		auto text = labelObject->AddComponent<Text>();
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

	bool IsDown(const InputControlState& state)
	{
		return state.pressed || state.held || state.released;
	}

	IInputDeviceProvider& GetDevices(const GameComponent& component)
	{
		auto* input = Guard::AgainstNullAssignment(component.GetGameObject()->CoreContext().input, NAME_OF(input));

		return *input->Devices();
	}

	void Lamp::Set(bool on)
	{
		if (on == isOn || box == nullptr)
			return;

		isOn = on;
		box->SetClass("on", on);
	}
}