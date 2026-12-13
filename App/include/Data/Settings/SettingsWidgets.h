#pragma once
#include <Engine/ECS/Component/UI/Dropdown.h>
#include <Engine/ECS/Component/UI/InputField.h>
#include <Engine/ECS/Component/UI/Slider.h>
#include <Engine/ECS/Component/UI/Toggle.h>
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>


/** @brief The widgets that show a setting, so a reset can write to them. */
struct SettingsWidgets
{
	DF2D::Engine::ComponentHandle<DF2D::Engine::Slider> masterVolume;

	DF2D::Engine::ComponentHandle<DF2D::Engine::Slider> musicVolume;

	DF2D::Engine::ComponentHandle<DF2D::Engine::Slider> sfxVolume;

	DF2D::Engine::ComponentHandle<DF2D::Engine::Toggle> fullscreen;

	DF2D::Engine::ComponentHandle<DF2D::Engine::Dropdown> resolution;

	DF2D::Engine::ComponentHandle<DF2D::Engine::InputField> playerName;
};