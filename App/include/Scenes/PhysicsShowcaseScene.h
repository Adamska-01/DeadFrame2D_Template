#pragma once
#include <Core/Math/Vector2.h>
#include <cstdint>
#include <Data/Components/Collision/PhysicsMaterial.h>
#include <deque>
#include <Engine/ECS/Component/Physics/RigidBody2D.h>
#include <Engine/ECS/Component/UI/Text.h>
#include <Engine/ECS/Entity/Object/Core/GameObject.h>
#include <Engine/ECS/Entity/Object/Handle/ObjectHandle.h>
#include <Engine/ECS/System/Scene/Scene.h>
#include <string>
#include <vector>


namespace DF2D::Core
{
	class PhysicsEngine2D;
}


/**
 * @brief Showcases the Box2D-backed physics system: bodies, colliders, contact events and debug draw.
 *
 * Static geometry (floor, walls, ramps) pens in the dynamic bodies the player drops. A sensor collider
 * on the floor acts as a boost pad: it reports overlaps through contact events instead of pushing
 * anything itself, and the scene answers each report by launching the body that caused it.
 *
 * Every control on the panel maps to one physics concept -- world gravity, the material a new body is
 * built with, collision filtering, and the debug overlay.
 */
class PhysicsShowcaseScene : public DF2D::Engine::Scene
{
private:
	/** @brief The shape a dropped body is given. */
	enum class SpawnShape
	{
		BOX,

		BALL,

		MIXED
	};


	/** @brief Dropping past this destroys the oldest body, so the scene can be left running. */
	static constexpr size_t MAX_BODIES = 40;


	DF2D::Core::PhysicsEngine2D* physicsEngine = nullptr;

	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> controlPanel;

	/** @brief The scrolling part of the sidebar, which every section and row is parented to. */
	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> controlList;

	/** @brief The live figures pinned under the sidebar's scrolling list; see CreateStat. */
	DF2D::Engine::ComponentHandle<DF2D::Engine::Text> bodiesText;

	DF2D::Engine::ComponentHandle<DF2D::Engine::Text> gravityText;

	/** @brief Live bodies in drop order, so the oldest is the one that gives way to a new one. */
	std::deque<DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>> bodies;

	/** @brief Paths to the sprites generated for this scene; see GenerateBodyTextures. */
	std::string boxTexturePath;

	std::string ballTexturePath;

	/**
	 * @brief Bodies the boost pad reported this frame.
	 *
	 * Contact handlers run inside the physics step, where the world is locked, so the launch is
	 * queued here and applied from Update instead.
	 */
	std::vector<DF2D::Engine::ComponentHandle<DF2D::Engine::RigidBody2D>> pendingBoosts;

	/**
	 * @brief The play area the static geometry encloses, in world units.
	 *
	 * Derived from the render target rather than hardcoded, so the level still fits the screen after
	 * the resolution is changed in the Settings scene.
	 */
	float playAreaHalfWidth = 0.0f;

	/** @brief World X of the pen's centre line: off-centre, because the sidebar takes the right. */
	float playAreaCenterX = 0.0f;

	/** @brief World Y of the ceiling: bodies are dropped from just below it. */
	float playAreaTopY = 0.0f;

	/** @brief World Y of the floor's top surface -- where bodies come to rest. */
	float floorSurfaceY = 0.0f;

	/**
	 * @brief The gravity the physics config booted with, which the gravity slider scales.
	 *
	 * The slider is a percentage of this rather than an absolute figure, so "100%" always means
	 * whatever PhysicsConfig.json calls normal.
	 */
	float baseGravityY = 9.81f;

	SpawnShape spawnShape = SpawnShape::MIXED;

	float bounciness = 0.2f;

	float friction = 0.3f;

	/** @brief Bodies collide with the level but pass through each other. */
	bool ghostLayer = false;

	/** @brief Speed in m/s the pad sends a body off at, worked out from the pen's height in Enter. */
	float boostLaunchSpeed = 0.0f;


	/**
	 * @brief Generates the box and ball sprites and stores their paths.
	 *
	 * Must run before the first drop: SpawnBody reads both paths.
	 */
	void GenerateBodyTextures();

	/**
	 * @brief Registers `pixels` as a texture and hangs it on `object` at exactly `size`.
	 *
	 * `sortOffset` is relative to SpriteRenderer's own default, so the level can be laid down behind
	 * the bodies that land on it.
	 */
	void AttachGeneratedSprite(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& object,
		const DF2D::Core::Vector2I& size,
		const std::vector<uint8_t>& pixels,
		int sortOffset);

	/** @brief Builds the floor, the walls and the ramps that keep the bodies on screen. */
	void CreateLevel();

	/**
	 * @brief Creates one immovable box: a static body plus a matching collider.
	 *
	 * `withSprite` is off for the pen's four sides, which are drawn together as a single frame.
	 */
	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> CreateStaticBox(
		const DF2D::Core::Vector2F& position,
		const DF2D::Core::Vector2F& size,
		float rotationDegrees = 0.0f,
		bool withSprite = true);

	/** @brief Creates the sensor that reports overlaps rather than blocking them. */
	void CreateBoostPad();

	/** @brief Drops one dynamic body from the top of the play area. */
	void SpawnBody();

	/** @brief Destroys every dropped body, leaving the level itself alone. */
	void ClearBodies();

	/** @brief The material every body has, from the current control values. */
	DF2D::Data::PhysicsMaterial BuildBodyMaterial() const;

	/** @brief The collision filter every body has: the default, or the ghost layer's. */
	DF2D::Data::FilterData BuildBodyFilter() const;

	/**
	 * @brief Calls `apply` with the collider of each body in the pen.
	 *
	 * How a control reaches bodies that already exist, rather than only the next one dropped.
	 */
	template <typename ApplyFn>
	void ForEachBodyCollider(ApplyFn&& apply);

	/** @brief Builds the sidebar: header, controls and live figures. `sidebarHeight` is in canvas units. */
	void CreateControlPanel(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& canvasObject,
		float sidebarHeight);

	/** @brief Builds Drop, Clear and Back along the sidebar's bottom edge, and the navigation for them. */
	void CreateActionButtons(const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& canvasObject);

	/** @brief Starts a new group in the sidebar: a gap, then a ruled heading. `parent` is the scrolling list, or the sidebar itself for what sits outside it. */
	void CreateSection(const std::string& heading, const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& parent);

	/** @brief Adds one labelled figure to `statRow` and returns the text that shows its value. */
	DF2D::Engine::ComponentHandle<DF2D::Engine::Text> CreateStat(
		const DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject>& statRow,
		const std::string& label);

	/** @brief Creates a labelled control row inside the panel. */
	DF2D::Engine::ObjectHandle<DF2D::Engine::GameObject> CreateRow(const std::string& label);

	/** @brief Creates a slider row and applies its value through the provided callback. */
	template <typename ApplyFn>
	void CreateSliderRow(
		const std::string& label,
		float minValue,
		float maxValue,
		float initialValue,
		const std::string& suffix,
		ApplyFn&& apply);

	/** @brief Creates a toggle row and applies its state through the provided callback. */
	template <typename ApplyFn>
	void CreateToggleRow(const std::string& label, bool initialValue, ApplyFn&& apply);


public:
	PhysicsShowcaseScene() = default;

	virtual ~PhysicsShowcaseScene() override = default;


	virtual void Enter() override;

	virtual void Update(float deltaTime) override;
};