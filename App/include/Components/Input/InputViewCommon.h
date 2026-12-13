#pragma once
#include <Core/Math/Color.h>
#include <Core/Math/Vector2.h>
#include <Data/Components/UI/Layout/UIAnchor.h>
#include <Data/Systems/Input/InputControlState.h>
#include <Engine/ECS/Component/UI/RectTransform.h>
#include <Engine/ECS/Component/UI/Text.h>
#include <Engine/ECS/Entity/Component/Core/GameComponent.h>
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <Engine/ECS/Entity/Object/Handle/ObjectHandle.h>
#include <optional>
#include <string>


namespace DF2D::Core
{
	class IInputDeviceProvider;
}


/** @brief Small building blocks shared by the parts of the Input showcase. */
namespace InputView
{
	/** @brief A box that lights up while its control is down. */
	struct Lamp
	{
		DF2D::Engine::ComponentHandle<DF2D::Engine::RectTransform> box;

		bool isOn = false;


		/** @brief Restyles only when the state changes. */
		void Set(bool on);
	};


	const DF2D::Core::Color TEXT_COLOR{ 0xe8, 0xe8, 0xec, 255 };
	const DF2D::Core::Color MUTED_COLOR{ 0x9a, 0x9a, 0xa4, 255 };
	const DF2D::Core::Color DIM_COLOR{ 0x6a, 0x6a, 0x74, 255 };
	const DF2D::Core::Color ACCENT_COLOR{ 0xe0, 0xa0, 0x30, 255 };


	/** @brief A styled rectangle, placed from its parent's top-left corner. */
	DF2D::Engine::ComponentHandle<DF2D::Engine::RectTransform> CreateBox(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& parent,
		const DF2D::Core::Vector2F& position,
		const DF2D::Core::Vector2F& size,
		const std::string& className);

	/**
	 * @brief One line of text, placed from its parent's top-left corner.
	 *
	 * @param color: Leave empty to inherit from the parent, so a class on the parent can change it.
	 */
	DF2D::Engine::ComponentHandle<DF2D::Engine::Text> CreateLabel(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& parent,
		const std::string& value,
		const DF2D::Core::Vector2F& position,
		const DF2D::Core::Vector2F& size,
		float fontSize,
		std::optional<DF2D::Core::Color> color = std::nullopt,
		DF2D::Data::TextAlignment alignment = DF2D::Data::TextAlignment::CENTER);

	/** @brief True while a control is down, including the frame it was let go, so a quick tap shows. */
	bool IsDown(const DF2D::Data::InputControlState& state);

	/** @brief The input devices of the scene the component lives in. Fetch it once, in Init, and keep it. */
	DF2D::Core::IInputDeviceProvider& GetDevices(const DF2D::Engine::GameComponent& component);
}