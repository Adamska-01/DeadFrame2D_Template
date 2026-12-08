#pragma once
#include <Core/Math/Color.h>
#include <Core/Math/Vector2.h>
#include <Engine/ECS/Component/UI/Button.h>
#include <Engine/ECS/Component/UI/Text.h>
#include <Engine/ECS/Entity/Component/Handle/ComponentHandle.h>
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <Engine/ECS/Entity/Object/Handle/ObjectHandle.h>
#include <Engine/ECS/System/Scene/Scene.h>
#include <functional>
#include <string>
#include <vector>


/**
 * @brief The template's main menu: a list of showcase scenes beside a live preview of one of them.
 *
 * The row last pointed at or focused decides what the preview shows. To add a showcase, add one entry
 * in CreateShowcases(); everything else is laid out from that list.
 */
class ExampleScene : public DF2D::Engine::Scene
{
private:
	/** @brief The preview window in world coordinates. */
	struct Area
	{
		float left = 0.0f;

		float top = 0.0f;

		float width = 0.0f;

		float height = 0.0f;
	};

	/** @brief Run each frame while a preview is on screen. May be empty. */
	using PreviewUpdate = std::function<void(float deltaTime)>;

	/** @brief One scene the menu can open. */
	struct Showcase
	{
		std::string name;

		std::string description;

		std::function<void()> open;

		/** @brief Spawns the preview, everything parented to root. Leave empty if there is none yet. */
		std::function<PreviewUpdate(const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& root, const Area& area)> preview;

		/** @brief Colour of one pixel of the window behind the preview. Leave empty for a plain one. */
		std::function<DF2D::Core::Color(int x, int y, int width, int height)> paint;

		/** @brief Filled in by the menu from paint. */
		std::string windowTexture;
	};


	std::vector<Showcase> showcases;

	std::vector<DF2D::Engine::ComponentHandle<DF2D::Engine::Button>> rows;

	DF2D::Engine::ComponentHandle<DF2D::Engine::Text> titleText;

	DF2D::Engine::ComponentHandle<DF2D::Engine::Text> descriptionText;

	DF2D::Engine::ComponentHandle<DF2D::Engine::Text> placeholderText;

	/** @brief Owns every object of the preview on screen, so destroying it clears the window. */
	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> previewRoot;

	PreviewUpdate previewUpdate;

	Area previewArea;

	/** @brief Canvas units to render-target pixels. */
	float uiScale = 1.0f;

	DF2D::Core::Vector2F canvasSize;

	DF2D::Core::Vector2F targetSize;

	int selected = -1;

	int lastHovered = -1;

	int lastFocused = -1;


	/** @brief Fills the list of showcases. */
	void CreateShowcases();

	/** @brief Paints the screen behind everything: a dot field. */
	void CreateBackdrop();

	/** @brief A few slow motes drifting up the whole screen. */
	void CreateAmbience();

	/** @brief Adds the logo, the line under it and the hint at the bottom. */
	void CreateHeader(const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& canvasObject);

	/** @brief Adds the caption under the preview window. */
	void CreateDetails(const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& canvasObject);

	/** @brief Spawns a button at a position measured from the canvas's top-left corner. */
	DF2D::Engine::ComponentHandle<DF2D::Engine::Button> CreateMenuButton(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& parent,
		const std::string& text,
		const DF2D::Core::Vector2F& position,
		const DF2D::Core::Vector2F& size);

	/** @brief Shows one showcase's preview and description. */
	void Select(int index);


public:
	ExampleScene() = default;

	virtual ~ExampleScene() override = default;


	virtual void Enter() override;

	virtual void Update(float deltaTime) override;
};