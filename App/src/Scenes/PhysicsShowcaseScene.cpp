#include "Constants/Paths/AppPaths.h"
#include "Scenes/ExampleScene.h"
#include "Scenes/PhysicsShowcaseScene.h"
#include <algorithm>
#include <cmath>
#include <Core/Context/Systems/Graphics/TextureManager.h>
#include <Core/Context/Systems/Physics/PhysicsEngine2D.h>
#include <Core/Context/Systems/Rendering/Renderer.h>
#include <Core/Math/Color.h>
#include <Core/Math/MathUtils.h>
#include <Core/Math/Vector2.h>
#include <cstdint>
#include <cstdio>
#include <Data/Components/Collision/CollisionInfo.h>
#include <Data/Components/Collision/FilterData.h>
#include <Data/Components/Physics/BodyDefinition2D.h>
#include <Data/Components/Physics/BodyType2D.h>
#include <Data/Components/UI/Layout/SizeFitMode.h>
#include <Data/Components/UI/Layout/UIAnchor.h>
#include <Engine/Blueprints/UI/ButtonBlueprint.h>
#include <Engine/Blueprints/UI/SliderBlueprint.h>
#include <Engine/Blueprints/UI/TextBlueprint.h>
#include <Engine/ECS/Component/Collisions/BoxCollider2D.h>
#include <Engine/ECS/Component/Collisions/CircleCollider2D.h>
#include <Engine/ECS/Component/Collisions/Collider2D.h>
#include <Engine/ECS/Component/Input/PlayerInput.h>
#include <Engine/ECS/Component/Rendering/Camera/Camera.h>
#include <Engine/ECS/Component/Rendering/SpriteRenderer.h>
#include <Engine/ECS/Component/Transform.h>
#include <Engine/ECS/Component/UI/Canvas.h>
#include <Engine/ECS/Component/UI/Dropdown.h>
#include <Engine/ECS/Component/UI/Image.h>
#include <Engine/ECS/Component/UI/Layout/ContentSizeFitter.h>
#include <Engine/ECS/Component/UI/Layout/HorizontalLayoutGroup.h>
#include <Engine/ECS/Component/UI/Layout/LayoutElement.h>
#include <Engine/ECS/Component/UI/Layout/VerticalLayoutGroup.h>
#include <Engine/ECS/Component/UI/RectTransform.h>
#include <Engine/ECS/Component/UI/ScrollView.h>
#include <Engine/ECS/Component/UI/Text.h>
#include <Engine/ECS/Component/UI/Toggle.h>
#include <Engine/ECS/Component/UI/UINavigator.h>
#include <Engine/ECS/System/Scene/SceneManager.h>
#include <random>
#include <string>
#include <vector>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Data;
using namespace DF2D::Constants;


namespace
{
	// --- Page ------------------------------------------------------------------------------------
	// Two columns on one grid: the pen on the left, a sidebar holding everything else on the right.
	// All of it in canvas units (dp), which the canvas scales with the render target.

	/** @brief The one margin used everywhere: screen edge to content, and pen to sidebar. */
	constexpr float SCREEN_MARGIN = 40.0f;

	/** @brief Roughly a quarter of the reference width, which leaves the pen two thirds of the screen. */
	constexpr float SIDEBAR_WIDTH = 520.0f;

	constexpr float SIDEBAR_PADDING = 32.0f;

	/** @brief The `.card` hairline. The sidebar is border-box, so this comes out of its width. */
	constexpr float SIDEBAR_BORDER = 1.0f;

	constexpr float CONTENT_WIDTH = SIDEBAR_WIDTH - (SIDEBAR_PADDING + SIDEBAR_BORDER) * 2.0f;

	/** @brief How far the sidebar's content sits from the right and bottom edges of the screen. */
	constexpr float CONTENT_INSET = SCREEN_MARGIN + SIDEBAR_BORDER + SIDEBAR_PADDING;


	// --- Sidebar content -------------------------------------------------------------------------
	/** @brief Gap between neighbouring items; a section break is this either side of a spacer. */
	constexpr float ITEM_SPACING = 12.0f;
	constexpr float SECTION_SPACER = 16.0f;

	constexpr float TITLE_HEIGHT = 52.0f;
	constexpr float HEADING_HEIGHT = 22.0f;

	constexpr float ROW_HEIGHT = 32.0f;
	constexpr float ROW_GAP = 16.0f;

	/** @brief Fits the longest label ("Ghost layer") with room to spare. */
	constexpr float LABEL_WIDTH = 112.0f;

	// SliderBlueprint hangs its number off the right of the bar: a 12dp gap, then a 56dp column.
	constexpr float SLIDER_VALUE_RESERVE = 68.0f;

	/** @brief Every control starts on the same column and, the number aside, ends on the same one. */
	constexpr float CONTROL_WIDTH = CONTENT_WIDTH - LABEL_WIDTH - ROW_GAP - SLIDER_VALUE_RESERVE;

	constexpr float SLIDER_HEIGHT = 20.0f;
	constexpr float TOGGLE_SIZE = 22.0f;

	constexpr int STAT_COUNT = 2;
	constexpr float STAT_HEIGHT = 50.0f;
	constexpr float STAT_WIDTH = (CONTENT_WIDTH - ROW_GAP * (STAT_COUNT - 1)) / STAT_COUNT;

	// Drop is what the scene is for, so it gets the full width and the accent; the other two share
	// the row under it.
	constexpr float PRIMARY_BUTTON_HEIGHT = 60.0f;
	constexpr float SECONDARY_BUTTON_HEIGHT = 52.0f;
	constexpr float SECONDARY_BUTTON_WIDTH = (CONTENT_WIDTH - ITEM_SPACING) * 0.5f;

	constexpr float BUTTON_BLOCK_HEIGHT = PRIMARY_BUTTON_HEIGHT + ITEM_SPACING + SECONDARY_BUTTON_HEIGHT;

	/**
	 * @brief Clear space between the foot of the scrolling list and the buttons.
	 *
	 * The same as between the description and the first heading: the group's gap, the section spacer
	 * the heading carries, and the group's gap again.
	 */
	constexpr float BUTTON_BLOCK_GAP = ITEM_SPACING + SECTION_SPACER + ITEM_SPACING;

	/** @brief Room for the list's scrollbar: a 12dp gap, then the engine's 10dp bar. */
	constexpr float SCROLLBAR_GUTTER = 22.0f;

	const Color MUTED_COLOR{ 0x9a, 0x9a, 0xa4, 255 };
	const Color LABEL_COLOR{ 0xc8, 0xc8, 0xd0, 255 };


	// --- Play area -------------------------------------------------------------------------------
	/** @brief Thickness of the floor, ceiling and walls, in pixels. */
	constexpr float WALL_THICKNESS = 24.0f;

	constexpr float RAMP_THICKNESS = 16.0f;
	constexpr float RAMP_ANGLE_DEGREES = 18.0f;

	/** @brief Horizontal spread of the drop point, as a fraction of the pen's half width. */
	constexpr float SPAWN_SPREAD_FRACTION = 0.55f;

	constexpr float SPAWN_HEADROOM = 60.0f;
	constexpr float SPAWN_TILT_DEGREES = 30.0f;

	constexpr float BOX_SIZE = 44.0f;
	constexpr float BALL_RADIUS = 22.0f;


	// --- Boost pad -------------------------------------------------------------------------------
	// Narrow on purpose: it should kick whatever lands on it without sweeping the whole floor clear,
	// so bodies still get to pile up either side of it.
	const Vector2F BOOST_PAD_SIZE{ 180.0f, 26.0f };

	/** @brief How high the pad throws a body at default gravity, as a fraction of the pen's height. */
	constexpr float BOOST_HEIGHT_FRACTION = 0.4f;

	/**
	 * @brief Sideways speed in m/s given at random to each launch.
	 *
	 * Without it a ball dropped dead centre comes straight back down onto the pad, for ever.
	 */
	constexpr float BOOST_DRIFT = 2.5f;


	// --- Collision layers ------------------------------------------------------------------------
	// Names, not raw bits: these resolve against Core/Resources/Configurations/Physics/CollisionMasks.json.
	constexpr std::string_view LEVEL_CATEGORY = "DEFAULT";
	constexpr std::string_view GHOST_CATEGORY = "MASK_5";


	// --- Body sprites ----------------------------------------------------------------------------
	// Generated at runtime rather than shipped as files: a body's sprite has to match its collider,
	// and the collider's size is a constant up here, not something an artist knows.
	const Color BOX_FILL_COLOR{ 0x4e, 0x5d, 0x7e, 255 };
	const Color BOX_BORDER_COLOR{ 0x9f, 0xb2, 0xd4, 255 };
	const Color BALL_FILL_COLOR{ 0xe0, 0xa0, 0x30, 255 };

	constexpr int BOX_BORDER_THICKNESS = 3;


	// --- Level sprites ---------------------------------------------------------------------------
	// The walls need a sprite of their own, or turning the collider outlines off leaves the bodies
	// resting on nothing. Darker and flatter than the bodies, so the level reads as scenery.
	const Color LEVEL_FILL_COLOR{ 0x24, 0x28, 0x33, 255 };
	const Color LEVEL_BORDER_COLOR{ 0x4a, 0x52, 0x66, 255 };

	constexpr int LEVEL_BORDER_THICKNESS = 2;

	// The pad is the one piece of level geometry that blocks nothing, so it is the one piece that
	// must not look like a wall: its own colour, and chevrons saying which way it throws things.
	const Color PAD_FILL_COLOR{ 0x3a, 0x2c, 0x12, 255 };
	const Color PAD_CHEVRON_COLOR{ 0xe0, 0xa0, 0x30, 255 };

	constexpr float PAD_CHEVRON_THICKNESS = 3.0f;


	/** @brief Writes one RGBA pixel, premultiplied by `coverage` so edges can be antialiased. */
	void WritePixel(std::vector<uint8_t>& pixels, size_t index, const Color& color, float coverage)
	{
		pixels[index + 0] = color.r;
		pixels[index + 1] = color.g;
		pixels[index + 2] = color.b;
		pixels[index + 3] = static_cast<uint8_t>(static_cast<float>(color.a) * coverage);
	}

	/** @brief A filled square with a lighter inset border, so a tumbling box reads as a box. */
	std::vector<uint8_t> BuildBoxPixels(int size)
	{
		auto pixels = std::vector<uint8_t>(static_cast<size_t>(size) * static_cast<size_t>(size) * 4, 0);

		for (auto y = 0; y < size; ++y)
		{
			for (auto x = 0; x < size; ++x)
			{
				auto isBorder = x < BOX_BORDER_THICKNESS
					|| y < BOX_BORDER_THICKNESS
					|| x >= size - BOX_BORDER_THICKNESS
					|| y >= size - BOX_BORDER_THICKNESS;

				auto index = (static_cast<size_t>(y) * static_cast<size_t>(size) + static_cast<size_t>(x)) * 4;

				WritePixel(pixels, index, isBorder ? BOX_BORDER_COLOR : BOX_FILL_COLOR, 1.0f);
			}
		}

		return pixels;
	}

	/** @brief A filled disc inscribed in a `size` square, its rim faded over the last pixel. */
	std::vector<uint8_t> BuildBallPixels(int size)
	{
		auto pixels = std::vector<uint8_t>(static_cast<size_t>(size) * static_cast<size_t>(size) * 4, 0);

		auto radius = static_cast<float>(size) * 0.5f;

		for (auto y = 0; y < size; ++y)
		{
			for (auto x = 0; x < size; ++x)
			{
				auto dx = static_cast<float>(x) + 0.5f - radius;
				auto dy = static_cast<float>(y) + 0.5f - radius;
				auto distance = std::sqrt(dx * dx + dy * dy);

				// One pixel of falloff at the rim: without it the disc's edge is a staircase.
				auto coverage = MathUtils::Clamp(radius - distance, 0.0f, 1.0f);

				if (coverage <= 0.0f)
					continue;

				auto index = (static_cast<size_t>(y) * static_cast<size_t>(size) + static_cast<size_t>(x)) * 4;

				WritePixel(pixels, index, BALL_FILL_COLOR, coverage);
			}
		}

		return pixels;
	}


	/**
	 * @brief A filled rectangle with an inset border, generated at the collider's exact size.
	 *
	 * Sized rather than stretched: a stretched border would thin out on the long pieces and the
	 * sprite would stop agreeing with the outline the debug drawer puts on top of it.
	 */
	std::vector<uint8_t> BuildSlabPixels(int width, int height)
	{
		auto pixels = std::vector<uint8_t>(static_cast<size_t>(width) * static_cast<size_t>(height) * 4, 0);

		for (auto y = 0; y < height; ++y)
		{
			for (auto x = 0; x < width; ++x)
			{
				auto isBorder = x < LEVEL_BORDER_THICKNESS
					|| y < LEVEL_BORDER_THICKNESS
					|| x >= width - LEVEL_BORDER_THICKNESS
					|| y >= height - LEVEL_BORDER_THICKNESS;

				auto index = (static_cast<size_t>(y) * static_cast<size_t>(width) + static_cast<size_t>(x)) * 4;

				WritePixel(pixels, index, isBorder ? LEVEL_BORDER_COLOR : LEVEL_FILL_COLOR, 1.0f);
			}
		}

		return pixels;
	}

	/**
	 * @brief The pen as one piece: a hollow rectangle `thickness` wide, bordered on both of its edges.
	 *
	 * Four slabs each carry a border all the way round, so where two meet their borders run side by
	 * side and the corner reads as two parts butted together. One sprite has no joins to show.
	 */
	std::vector<uint8_t> BuildFramePixels(int width, int height, int thickness)
	{
		auto pixels = std::vector<uint8_t>(static_cast<size_t>(width) * static_cast<size_t>(height) * 4, 0);

		for (auto y = 0; y < height; ++y)
		{
			for (auto x = 0; x < width; ++x)
			{
				// How far in from the nearest outer edge: the band is everything nearer than its thickness.
				auto depth = std::min(std::min(x, width - 1 - x), std::min(y, height - 1 - y));

				if (depth >= thickness)
					continue;

				auto isBorder = depth < LEVEL_BORDER_THICKNESS || depth >= thickness - LEVEL_BORDER_THICKNESS;

				auto index = (static_cast<size_t>(y) * static_cast<size_t>(width) + static_cast<size_t>(x)) * 4;

				WritePixel(pixels, index, isBorder ? LEVEL_BORDER_COLOR : LEVEL_FILL_COLOR, 1.0f);
			}
		}

		return pixels;
	}

	/** @brief The sensor pad: repeating upward chevrons on a dark ground. */
	std::vector<uint8_t> BuildPadPixels(int width, int height)
	{
		auto pixels = std::vector<uint8_t>(static_cast<size_t>(width) * static_cast<size_t>(height) * 4, 0);

		// One chevron spans twice its height, so the strokes sit at 45 degrees whatever the pad's size.
		auto cellWidth = static_cast<float>(height) * 2.0f;
		auto halfCell = cellWidth * 0.5f;

		for (auto y = 0; y < height; ++y)
		{
			for (auto x = 0; x < width; ++x)
			{
				auto cellX = std::fmod(static_cast<float>(x), cellWidth);

				// Distance from the cell's centre line, which is where the chevron's apex sits.
				auto fromApex = std::fabs(cellX - halfCell);
				auto isChevron = std::fabs(static_cast<float>(y) - fromApex) < PAD_CHEVRON_THICKNESS;

				auto index = (static_cast<size_t>(y) * static_cast<size_t>(width) + static_cast<size_t>(x)) * 4;

				WritePixel(pixels, index, isChevron ? PAD_CHEVRON_COLOR : PAD_FILL_COLOR, 1.0f);
			}
		}

		return pixels;
	}


	std::mt19937& Rng()
	{
		static std::mt19937 rng{ std::random_device{}() };

		return rng;
	}

	float RandomRange(float minValue, float maxValue)
	{
		return std::uniform_real_distribution<float>(minValue, maxValue)(Rng());
	}

	std::string FormatOneDecimal(float value)
	{
		char buffer[32];

		std::snprintf(buffer, sizeof(buffer), "%.1f", value);

		return std::string(buffer);
	}
}


void PhysicsShowcaseScene::GenerateBodyTextures()
{
	auto* textureManager = SceneManager::GetCoreContext().textureManager;

	if (textureManager == nullptr)
		return;

	auto boxSize = static_cast<int>(BOX_SIZE);
	auto ballSize = static_cast<int>(BALL_RADIUS * 2.0f);

	boxTexturePath = textureManager->RegisterGeneratedTexture(
		BuildBoxPixels(boxSize),
		Vector2I(boxSize, boxSize));

	ballTexturePath = textureManager->RegisterGeneratedTexture(
		BuildBallPixels(ballSize),
		Vector2I(ballSize, ballSize));
}

void PhysicsShowcaseScene::AttachGeneratedSprite(
	const ObjectHandle<GameObject>& object,
	const Vector2I& size,
	const std::vector<uint8_t>& pixels,
	int sortOffset)
{
	auto* textureManager = SceneManager::GetCoreContext().textureManager;

	if (textureManager == nullptr)
		return;

	auto sprite = object->AddComponent<SpriteRenderer>(textureManager->RegisterGeneratedTexture(pixels, size));

	sprite->SetDrawSize(size);
	sprite->SetSortOrder(sprite->GetSortOrder() + sortOffset);
}

ObjectHandle<GameObject> PhysicsShowcaseScene::CreateStaticBox(
	const Vector2F& position,
	const Vector2F& size,
	float rotationDegrees,
	bool withSprite)
{
	auto boxObject = GameObject::Instantiate<GameObject>();

	// Set before the body is added: RigidBody2D::Init seeds the body from the transform it finds.
	boxObject->GetTransform()->SetWorldPosition(position);
	boxObject->GetTransform()->SetWorldRotation(rotationDegrees);

	boxObject->AddComponent<RigidBody2D>(BodyDefinition2D
	{
		.position = position,
		.type = BodyType2D::Static
	});

	boxObject->AddComponent<BoxCollider2D>(size);

	if (!withSprite)
		return boxObject;

	// Behind the bodies, so a box resting against a wall is drawn on top of it.
	auto spriteSize = Vector2I(static_cast<int>(size.x), static_cast<int>(size.y));

	AttachGeneratedSprite(boxObject, spriteSize, BuildSlabPixels(spriteSize.x, spriteSize.y), -2);

	return boxObject;
}

void PhysicsShowcaseScene::CreateLevel()
{
	// Pen: floor, ceiling and two walls, so nothing dropped can leave the screen.
	auto floorWidth = playAreaHalfWidth * 2.0f + WALL_THICKNESS * 2.0f;

	// Colliders only: four boxes are what the physics needs, but the pen is drawn as the one frame
	// below, so its corners are corners and not the ends of four separate slabs.
	CreateStaticBox(
		Vector2F(playAreaCenterX, floorSurfaceY + WALL_THICKNESS * 0.5f),
		Vector2F(floorWidth, WALL_THICKNESS),
		0.0f,
		false);

	CreateStaticBox(
		Vector2F(playAreaCenterX, playAreaTopY - WALL_THICKNESS * 0.5f),
		Vector2F(floorWidth, WALL_THICKNESS),
		0.0f,
		false);

	auto wallHeight = floorSurfaceY - playAreaTopY;
	auto wallCenterY = (floorSurfaceY + playAreaTopY) * 0.5f;

	CreateStaticBox(
		Vector2F(playAreaCenterX - playAreaHalfWidth - WALL_THICKNESS * 0.5f, wallCenterY),
		Vector2F(WALL_THICKNESS, wallHeight),
		0.0f,
		false);

	CreateStaticBox(
		Vector2F(playAreaCenterX + playAreaHalfWidth + WALL_THICKNESS * 0.5f, wallCenterY),
		Vector2F(WALL_THICKNESS, wallHeight),
		0.0f,
		false);

	auto frameObject = GameObject::Instantiate<GameObject>();
	frameObject->GetTransform()->SetWorldPosition(Vector2F(playAreaCenterX, wallCenterY));

	auto frameSize = Vector2I(
		static_cast<int>(floorWidth),
		static_cast<int>(wallHeight + WALL_THICKNESS * 2.0f));

	AttachGeneratedSprite(
		frameObject,
		frameSize,
		BuildFramePixels(frameSize.x, frameSize.y, static_cast<int>(WALL_THICKNESS)),
		-2);

	// Two ramps at different heights: something for the friction and bounciness sliders to act on,
	// and the reason a rolling ball behaves differently from a tumbling box.
	auto rampWidth = playAreaHalfWidth * 0.55f;
	auto rampOffsetX = playAreaHalfWidth * 0.45f;
	auto upperRampY = playAreaTopY + wallHeight * 0.34f;
	auto lowerRampY = playAreaTopY + wallHeight * 0.58f;

	CreateStaticBox(
		Vector2F(playAreaCenterX - rampOffsetX, upperRampY),
		Vector2F(rampWidth, RAMP_THICKNESS),
		-RAMP_ANGLE_DEGREES);

	CreateStaticBox(
		Vector2F(playAreaCenterX + rampOffsetX, lowerRampY),
		Vector2F(rampWidth, RAMP_THICKNESS),
		RAMP_ANGLE_DEGREES);
}

void PhysicsShowcaseScene::CreateBoostPad()
{
	auto padY = floorSurfaceY - BOOST_PAD_SIZE.y * 0.5f;
	auto padPosition = Vector2F(playAreaCenterX, padY);

	auto padObject = GameObject::Instantiate<GameObject>();
	padObject->GetTransform()->SetWorldPosition(padPosition);

	padObject->AddComponent<RigidBody2D>(BodyDefinition2D
	{
		.position = padPosition,
		.type = BodyType2D::Static
	});

	// A sensor takes part in collision detection but not in collision response: left to itself a
	// body would sink straight through it onto the floor. All it does is report the overlap, and
	// the launch in Update is the scene's answer to that report, not the solver's.
	auto padMaterial = PhysicsMaterial();
	padMaterial.isSensor = true;

	auto padCollider = padObject->AddComponent<BoxCollider2D>(
		BOOST_PAD_SIZE,
		Vector2F::Zero,
		0.0f,
		padMaterial);

	// Deliberately unlike the walls: this one is not solid, and nothing about a plain slab would
	// say so.
	auto padSpriteSize = Vector2I(
		static_cast<int>(BOOST_PAD_SIZE.x),
		static_cast<int>(BOOST_PAD_SIZE.y));

	AttachGeneratedSprite(padObject, padSpriteSize, BuildPadPixels(padSpriteSize.x, padSpriteSize.y), -1);

	padCollider->RegisterContactEnterHandler(padCollider, [this](const CollisionInfo& info)
	{
		auto other = info.otherGameObject;

		if (other == nullptr)
			return;

		auto otherBody = other->GetComponent<RigidBody2D>();

		if (otherBody == nullptr)
			return;

		// Contact handlers run inside the physics step, with the world locked. Queue the launch and
		// let Update apply it on the other side of the step.
		pendingBoosts.push_back(otherBody);
	});
}

FilterData PhysicsShowcaseScene::BuildBodyFilter() const
{
	auto filter = FilterData();

	if (ghostLayer && physicsEngine != nullptr)
	{
		// A ghost body is in its own category and only masks the level's, so it still lands on the
		// floor and still trips the sensor, but two ghosts never see each other.
		const auto& masks = physicsEngine->GetCollisionMasks();

		filter.categoryBits = masks.GetMaskFlagByName(std::string(GHOST_CATEGORY));
		filter.maskBits = masks.GetMaskFlagByName(std::string(LEVEL_CATEGORY));
	}

	return filter;
}

PhysicsMaterial PhysicsShowcaseScene::BuildBodyMaterial() const
{
	// The same three values the controls push onto the bodies already in the pen, so a body dropped
	// now is indistinguishable from one dropped before the last change.
	auto material = PhysicsMaterial();
	material.friction = friction;
	material.restitution = bounciness;
	material.filter = BuildBodyFilter();

	return material;
}

template <typename ApplyFn>
void PhysicsShowcaseScene::ForEachBodyCollider(ApplyFn&& apply)
{
	for (const auto& body : bodies)
	{
		if (body == nullptr)
			continue;

		// A body has one or the other, never both: see SpawnBody.
		if (auto circle = body->GetComponent<CircleCollider2D>())
		{
			apply(*circle);
		}
		else if (auto box = body->GetComponent<BoxCollider2D>())
		{
			apply(*box);
		}
	}
}

void PhysicsShowcaseScene::SpawnBody()
{
	auto isBall = spawnShape == SpawnShape::BALL
		|| (spawnShape == SpawnShape::MIXED && RandomRange(0.0f, 1.0f) < 0.5f);

	auto spawnSpread = playAreaHalfWidth * SPAWN_SPREAD_FRACTION;
	auto spawnPosition = Vector2F(
		playAreaCenterX + RandomRange(-spawnSpread, spawnSpread),
		playAreaTopY + SPAWN_HEADROOM);

	auto bodyObject = GameObject::Instantiate<GameObject>();
	bodyObject->GetTransform()->SetWorldPosition(spawnPosition);
	bodyObject->GetTransform()->SetWorldRotation(RandomRange(-SPAWN_TILT_DEGREES, SPAWN_TILT_DEGREES));

	bodyObject->AddComponent<RigidBody2D>(BodyDefinition2D
	{
		.position = spawnPosition,
		.type = BodyType2D::Dynamic
	});

	auto material = BuildBodyMaterial();

	// The collider carries the shape, so this is also what the debug drawer outlines.
	if (isBall)
	{
		bodyObject->AddComponent<CircleCollider2D>(BALL_RADIUS, Vector2F::Zero, material);
	}
	else
	{
		bodyObject->AddComponent<BoxCollider2D>(Vector2F(BOX_SIZE, BOX_SIZE), Vector2F::Zero, 0.0f, material);
	}

	// Sprite and collider are separate: the sprite is drawn at the collider's size so the two agree,
	// which is what makes the debug outlines line up with what the renderer put on screen.
	auto spriteSize = isBall
		? static_cast<int>(BALL_RADIUS * 2.0f)
		: static_cast<int>(BOX_SIZE);

	auto sprite = bodyObject->AddComponent<SpriteRenderer>(isBall ? ballTexturePath : boxTexturePath);

	sprite->SetDrawSize(Vector2I(spriteSize, spriteSize));

	bodies.push_back(bodyObject);

	// Oldest out first, so the scene can be left dropping bodies without growing without bound.
	while (bodies.size() > MAX_BODIES)
	{
		auto oldest = bodies.front();

		bodies.pop_front();

		if (oldest != nullptr)
		{
			oldest->Destroy();
		}
	}
}

void PhysicsShowcaseScene::ClearBodies()
{
	for (const auto& body : bodies)
	{
		if (body != nullptr)
		{
			body->Destroy();
		}
	}

	bodies.clear();

	// Queued launches name bodies that are about to stop existing.
	pendingBoosts.clear();

}

ObjectHandle<GameObject> PhysicsShowcaseScene::CreateRow(const std::string& label)
{
	auto rowObject = GameObject::Instantiate<GameObject>();
	rowObject->SetParent(controlList);
	rowObject->AddComponent<RectTransform>()->SetSizeDelta({ CONTENT_WIDTH, ROW_HEIGHT });
	rowObject->AddComponent<HorizontalLayoutGroup>()->SetSpacing(ROW_GAP);
	rowObject->GetComponent<RectTransform>()->AddClass("row");

	auto labelObject = GameObject::Instantiate<GameObject>();
	labelObject->SetParent(rowObject);

	// Keep the label's rect smaller than the row so the row's alignment centres it with the control.
	auto labelRect = labelObject->AddComponent<RectTransform>();
	labelRect->SetSizeDelta({ LABEL_WIDTH, ROW_HEIGHT * 0.6f });
	labelRect->AddClass("row-label");

	auto labelText = labelObject->AddComponent<Text>();
	labelText->SetText(label);
	labelText->SetFontSize(16.0f);
	labelText->SetColor(LABEL_COLOR);
	labelText->SetAlignment(TextAlignment::LEFT);
	labelText->SetWordWrap(false);

	return rowObject;
}

template <typename ApplyFn>
void PhysicsShowcaseScene::CreateSliderRow(
	const std::string& label,
	float minValue,
	float maxValue,
	float initialValue,
	const std::string& suffix,
	ApplyFn&& apply)
{
	auto row = CreateRow(label);

	auto sliderObject = GameObject::Instantiate<SliderBlueprint>(
		Vector2F(CONTROL_WIDTH, SLIDER_HEIGHT),
		minValue,
		maxValue,
		initialValue);
	sliderObject->SetParent(row);

	sliderObject->SetValueSuffix(suffix);

	auto slider = sliderObject->GetSlider();
	slider->OnValueChanged.AddHandle(slider, apply);

	// Apply the initial value to keep the scene state in sync with the control.
	apply(initialValue);
}

template <typename ApplyFn>
void PhysicsShowcaseScene::CreateToggleRow(const std::string& label, bool initialValue, ApplyFn&& apply)
{
	auto row = CreateRow(label);

	auto toggleObject = GameObject::Instantiate<GameObject>();
	toggleObject->SetParent(row);
	toggleObject->AddComponent<RectTransform>()->SetSizeDelta({ TOGGLE_SIZE, TOGGLE_SIZE });

	auto toggle = toggleObject->AddComponent<Toggle>();
	toggle->SetIsOn(initialValue);
	toggle->OnValueChanged.AddHandle(toggle, apply);

	apply(initialValue);
}

void PhysicsShowcaseScene::CreateSection(const std::string& heading, const ObjectHandle<GameObject>& parent)
{
	// A vertical group has one spacing for all its children, so a section break is an empty item:
	// the group's gap falls either side of it and the sections end up further apart than the rows.
	auto spacerObject = GameObject::Instantiate<GameObject>();
	spacerObject->SetParent(parent);
	spacerObject->AddComponent<RectTransform>()->SetSizeDelta({ CONTENT_WIDTH, SECTION_SPACER });

	auto headingObject = GameObject::Instantiate<GameObject>();
	headingObject->SetParent(parent);
	headingObject->AddComponent<RectTransform>()->SetSizeDelta({ CONTENT_WIDTH, HEADING_HEIGHT });
	headingObject->GetComponent<RectTransform>()->AddClass("card-heading");

	auto headingText = headingObject->AddComponent<Text>();
	headingText->SetText(heading);
	headingText->SetFontSize(14.0f);
	headingText->SetColor(MUTED_COLOR);
	headingText->SetAlignment(TextAlignment::LEFT);
	headingText->SetWordWrap(false);
}

ComponentHandle<Text> PhysicsShowcaseScene::CreateStat(
	const ObjectHandle<GameObject>& statRow,
	const std::string& label)
{
	auto statObject = GameObject::Instantiate<GameObject>();
	statObject->SetParent(statRow);
	statObject->AddComponent<RectTransform>()->SetSizeDelta({ STAT_WIDTH, STAT_HEIGHT });
	statObject->AddComponent<VerticalLayoutGroup>()->SetSpacing(4.0f);

	// Small and quiet over large and bright: the number is what gets read, the label only names it.
	auto labelObject = GameObject::Instantiate<GameObject>();
	labelObject->SetParent(statObject);
	labelObject->AddComponent<RectTransform>()->SetSizeDelta({ STAT_WIDTH, 16.0f });
	labelObject->GetComponent<RectTransform>()->AddClass("stat-label");

	auto labelText = labelObject->AddComponent<Text>();
	labelText->SetText(label);
	labelText->SetFontSize(12.0f);
	labelText->SetColor(MUTED_COLOR);
	labelText->SetAlignment(TextAlignment::LEFT);
	labelText->SetWordWrap(false);

	auto valueObject = GameObject::Instantiate<GameObject>();
	valueObject->SetParent(statObject);
	valueObject->AddComponent<RectTransform>()->SetSizeDelta({ STAT_WIDTH, 30.0f });

	auto valueText = valueObject->AddComponent<Text>();
	valueText->SetFontSize(22.0f);
	valueText->SetAlignment(TextAlignment::LEFT);
	valueText->SetWordWrap(false);

	return valueText;
}

void PhysicsShowcaseScene::CreateControlPanel(const ObjectHandle<GameObject>& canvasObject, float sidebarHeight)
{
	controlPanel = GameObject::Instantiate<GameObject>();
	controlPanel->SetParent(canvasObject);

	// `.sidebar` makes this box border-box. A layout group's padding is real padding, so without it
	// the box grows past the size asked for here, to the right and downwards, and stops lining up
	// with anything placed by the same numbers.
	auto panelRect = controlPanel->AddComponent<RectTransform>();
	panelRect->SetAnchorPreset(UIAnchor::TOP_RIGHT);
	panelRect->SetAnchoredPosition(Vector2F(-SCREEN_MARGIN, SCREEN_MARGIN));
	panelRect->SetSizeDelta(Vector2F(SIDEBAR_WIDTH, sidebarHeight));
	panelRect->AddClass("card");
	panelRect->AddClass("sidebar");

	controlPanel->AddComponent<Image>();

	auto panelLayout = controlPanel->AddComponent<VerticalLayoutGroup>();
	panelLayout->SetSpacing(ITEM_SPACING);

	// The bottom padding is where the buttons go: they are placed over it by CreateActionButtons,
	// and reserving it here is what stops the list above from running underneath them.
	panelLayout->SetPadding(LayoutPadding
	{
		.left = SIDEBAR_PADDING,
		.right = SIDEBAR_PADDING,
		.top = SIDEBAR_PADDING,
		.bottom = SIDEBAR_PADDING + BUTTON_BLOCK_HEIGHT + BUTTON_BLOCK_GAP
	});

	// --- Header ---
	auto titleObject = GameObject::Instantiate<GameObject>();
	titleObject->SetParent(controlPanel);
	titleObject->AddComponent<RectTransform>()->SetSizeDelta({ CONTENT_WIDTH, TITLE_HEIGHT });
	titleObject->GetComponent<RectTransform>()->AddClass("title");

	auto titleText = titleObject->AddComponent<Text>();
	titleText->SetText("Physics");
	titleText->SetFontSize(40.0f);
	titleText->SetAlignment(TextAlignment::LEFT);
	titleText->SetWordWrap(false);

	// Fixed width, height from the text: the copy wraps to however many lines the column gives it,
	// and whatever follows starts where it actually ends.
	auto descriptionObject = GameObject::Instantiate<GameObject>();
	descriptionObject->SetParent(controlPanel);
	descriptionObject->AddComponent<RectTransform>()->SetSizeDelta({ CONTENT_WIDTH, 100.0f });
	descriptionObject->AddComponent<ContentSizeFitter>()->SetVerticalFit(SizeFitMode::FIT_CONTENT);

	auto descriptionText = descriptionObject->AddComponent<Text>();
	descriptionText->SetText(
		"Bodies and colliders simulated by Box2D. "
		"Drop objects into the scene and watch them bounce, slide, and "
		"interact with the platforms. Touch the launch pad to send them "
		"flying back into the air.");
	descriptionText->SetFontSize(16.0f);
	descriptionText->SetColor(MUTED_COLOR);
	descriptionText->SetAlignment(TextAlignment::LEFT);

	// --- The list: everything below the header, in a view that scrolls once it outgrows the sidebar ---
	controlList = GameObject::Instantiate<GameObject>();
	controlList->SetParent(controlPanel);
	controlList->AddComponent<RectTransform>();

	// No height of its own: it grows into whatever the header leaves, down to the padding kept for
	// the buttons. Wider than the content column by the scrollbar's gutter, which puts the bar in
	// the sidebar's right padding. The rows keep their width, so nothing shifts when it appears.
	auto listSizing = controlList->AddComponent<LayoutElement>();
	listSizing->SetPreferredSize(Vector2F(CONTENT_WIDTH + SCROLLBAR_GUTTER, 0.0f));
	listSizing->SetFlexGrow(1.0f);

	controlList->AddComponent<ScrollView>();
	controlList->AddComponent<VerticalLayoutGroup>()->SetSpacing(ITEM_SPACING);

	// --- Next drop: a body's shape is what it was built as, so this cannot reach the ones already
	// in the pen. Three whole options, which is a list to pick from rather than a range to slide. ---
	CreateSection("Applied On Next drop", controlList);

	auto shapeRow = CreateRow("Shape");

	auto shapeObject = GameObject::Instantiate<GameObject>();
	shapeObject->SetParent(shapeRow);
	shapeObject->AddComponent<RectTransform>()->SetSizeDelta({ CONTROL_WIDTH, ROW_HEIGHT });

	auto shapeDropdown = shapeObject->AddComponent<Dropdown>();
	shapeDropdown->SetOptions({ "Box", "Ball", "Mixed" });
	shapeDropdown->SetSelectedIndex(static_cast<int>(SpawnShape::MIXED));
	shapeDropdown->OnValueChanged.AddHandle(shapeDropdown, [this](int index)
	{
		spawnShape = static_cast<SpawnShape>(index);
	});

	// --- World: every control here acts at once, on everything already in the pen ---
	CreateSection("Applied To World", controlList);

	// Gravity as a percentage of whatever PhysicsConfig.json calls normal, so 100% is the engine's
	// own default rather than a number this scene made up. The readout shows the absolute figure.
	CreateSliderRow("Gravity", 0.0f, 250.0f, 100.0f, "%", [this](float value)
	{
		if (physicsEngine == nullptr)
			return;

		physicsEngine->SetGravity(Vector2F(0.0f, baseGravityY * value / 100.0f));
	});

	// Friction, restitution and the collision filter belong to a body's fixture, not to the world.
	// What makes them world controls here is that each one is written to every live fixture, in
	// place, and kept for the next body to be built with. The level keeps its own material.
	CreateSliderRow("Bounciness", 0.0f, 95.0f, 20.0f, "%", [this](float value)
	{
		bounciness = value / 100.0f;

		ForEachBodyCollider([this](Collider2D& collider) { collider.SetRestitution(bounciness); });
	});

	CreateSliderRow("Friction", 0.0f, 100.0f, 30.0f, "%", [this](float value)
	{
		friction = value / 100.0f;

		ForEachBodyCollider([this](Collider2D& collider) { collider.SetFriction(friction); });
	});

	// On: bodies stop seeing each other and a pile sinks into itself. Off: whatever is overlapping
	// at that moment is pushed apart by the solver, which is why the pile jumps.
	CreateToggleRow("Ghost layer", false, [this](bool isOn)
	{
		ghostLayer = isOn;

		auto filter = BuildBodyFilter();

		ForEachBodyCollider([&filter](Collider2D& collider) { collider.SetFilter(filter); });
	});

	// Everything in the scene has a sprite, so turning this off leaves a working level behind rather
	// than an empty screen: what goes is the shape, AABB and contact-pair overlay on top of it.
	CreateToggleRow("Outlines", false, [this](bool isOn)
	{
		if (physicsEngine == nullptr)
			return;

		physicsEngine->SetDebugDrawEnabled(isOn);
	});

	// --- Live: read only, and outside the scrolling list. Pinned under it so the figures stay in view
	// whatever the list is scrolled to. It is a sibling of the list, after it, so the list takes the
	// space between the header and this. ---
	CreateSection("Live", controlPanel);

	auto statRow = GameObject::Instantiate<GameObject>();
	statRow->SetParent(controlPanel);
	statRow->AddComponent<RectTransform>()->SetSizeDelta({ CONTENT_WIDTH, STAT_HEIGHT });
	statRow->AddComponent<HorizontalLayoutGroup>()->SetSpacing(ROW_GAP);

	bodiesText = CreateStat(statRow, "Bodies");
	gravityText = CreateStat(statRow, "Gravity");
}

void PhysicsShowcaseScene::CreateActionButtons(const ObjectHandle<GameObject>& canvasObject)
{
	// Children of the canvas rather than of the sidebar: the sidebar is a layout group, which stacks
	// from the top, and these belong on its bottom edge whatever sits above them. Placed by the same
	// insets as the sidebar's content, so their edges land on its content column.
	auto secondaryRowY = -CONTENT_INSET;
	auto primaryRowY = secondaryRowY - SECONDARY_BUTTON_HEIGHT - ITEM_SPACING;

	auto dropButtonObj = GameObject::Instantiate<ButtonBlueprint>(
		"Drop",
		UIAnchor::BOTTOM_RIGHT,
		Vector2F(-CONTENT_INSET, primaryRowY),
		Vector2F(CONTENT_WIDTH, PRIMARY_BUTTON_HEIGHT));
	dropButtonObj->SetParent(canvasObject);

	auto dropButton = dropButtonObj->GetButton();
	dropButton->AddClass("primary");
	dropButton->OnClick.AddHandle(dropButton, [this]() { SpawnBody(); });

	auto clearButtonObj = GameObject::Instantiate<ButtonBlueprint>(
		"Clear",
		UIAnchor::BOTTOM_RIGHT,
		Vector2F(-CONTENT_INSET - SECONDARY_BUTTON_WIDTH - ITEM_SPACING, secondaryRowY),
		Vector2F(SECONDARY_BUTTON_WIDTH, SECONDARY_BUTTON_HEIGHT));
	clearButtonObj->SetParent(canvasObject);

	auto clearButton = clearButtonObj->GetButton();
	clearButton->AddClass("secondary");
	clearButton->OnClick.AddHandle(clearButton, [this]() { ClearBodies(); });

	auto backButtonObj = GameObject::Instantiate<ButtonBlueprint>(
		"Back",
		UIAnchor::BOTTOM_RIGHT,
		Vector2F(-CONTENT_INSET, secondaryRowY),
		Vector2F(SECONDARY_BUTTON_WIDTH, SECONDARY_BUTTON_HEIGHT));
	backButtonObj->SetParent(canvasObject);

	auto backButton = backButtonObj->GetButton();
	backButton->AddClass("secondary");
	backButton->OnClick.AddHandle(backButton, []() { SceneManager::LoadScene<ExampleScene>(); });

	// Required for controller/keyboard navigation.
	canvasObject->AddComponent<PlayerInput>("Player1");

	auto navigator = canvasObject->AddComponent<UINavigator>();
	navigator->SetFirstSelected(dropButton);
}


void PhysicsShowcaseScene::Enter()
{
	auto coreContext = SceneManager::GetCoreContext();

	physicsEngine = coreContext.physicsEngine;

	auto renderTargetSize = coreContext.renderer->GetResolutionTarget();
	auto targetWidth = static_cast<float>(renderTargetSize.x);
	auto targetHeight = static_cast<float>(renderTargetSize.y);

	// Canvas first: the pen is laid out against the sidebar, and the sidebar is in canvas units.
	auto canvasObject = GameObject::Instantiate<GameObject>();
	auto canvas = canvasObject->AddComponent<Canvas>();
	canvas->LoadStyleSheet(std::string(Constants::Paths::Files::THEME_STYLESHEET));
	canvas->LoadStyleSheet(std::string(Constants::Paths::Files::EXAMPLE_STYLESHEET));

	// The canvas has not been initialised yet, so its scale factor is not there to be asked for.
	// This is the same figure it will arrive at: the geometric mean of the two axis scales, which
	// is what its default even match between width and height comes to.
	auto referenceResolution = canvas->GetReferenceResolution();
	auto uiScale = std::sqrt(
		(targetWidth / static_cast<float>(referenceResolution.x))
		* (targetHeight / static_cast<float>(referenceResolution.y)));

	// The pen's outer edges, in render-target pixels: one margin in from the screen on three sides
	// and one margin short of the sidebar on the fourth, so its top and bottom line up with the
	// sidebar's.
	//
	// Whole pixels, and an even width and height so the centre is a whole pixel too. The pen is one
	// generated sprite drawn 1:1, and one whose edges fall between pixels is sampled unevenly: its
	// borders come out a pixel thicker on one side than the other, with a stray pixel at the inner
	// corners. At the reference resolution the numbers are whole already; at any other the UI scale
	// makes them fractional.
	auto stageLeft = std::round(SCREEN_MARGIN * uiScale);
	auto stageTop = std::round(SCREEN_MARGIN * uiScale);

	auto stageWidth = 2.0f * std::round((targetWidth - (SCREEN_MARGIN * 2.0f + SIDEBAR_WIDTH) * uiScale - stageLeft) * 0.5f);
	auto stageHeight = 2.0f * std::round((targetHeight - SCREEN_MARGIN * uiScale - stageTop) * 0.5f);

	auto stageRight = stageLeft + stageWidth;
	auto stageBottom = stageTop + stageHeight;

	// The world camera is centred on its transform, so world (0, 0) is the middle of the screen and
	// screen positions have to have half the render target taken off them.
	playAreaCenterX = (stageLeft + stageRight) * 0.5f - targetWidth * 0.5f;
	playAreaHalfWidth = (stageRight - stageLeft) * 0.5f - WALL_THICKNESS;
	playAreaTopY = stageTop + WALL_THICKNESS - targetHeight * 0.5f;
	floorSurfaceY = stageBottom - WALL_THICKNESS - targetHeight * 0.5f;

	if (physicsEngine != nullptr)
	{
		baseGravityY = physicsEngine->GetGravity().y;

		// v = sqrt(2gh): the speed that carries a body to the height asked for under default gravity.
		// Fixed from here on, so the gravity slider visibly changes how high the same launch goes.
		auto launchHeight = (floorSurfaceY - playAreaTopY)
			* BOOST_HEIGHT_FRACTION
			* physicsEngine->GetPhysicsConfig().meterPerPixel;

		boostLaunchSpeed = std::sqrt(2.0f * std::fabs(baseGravityY) * launchHeight);
	}

	// Camera (without one, nothing will render!)
	auto cameraObj = GameObject::Instantiate<GameObject>();
	cameraObj->AddComponent<Camera>();

	// Before anything can be dropped: SpawnBody needs both sprite paths.
	GenerateBodyTextures();

	CreateLevel();
	CreateBoostPad();

	CreateControlPanel(canvasObject, targetHeight / uiScale - SCREEN_MARGIN * 2.0f);
	CreateActionButtons(canvasObject);
}

void PhysicsShowcaseScene::Update(float deltaTime)
{
	Scene::Update(deltaTime);

	// Applied here, outside the step the sensor reported from, where the world is no longer locked.
	//
	// The velocity is set, not added to. An impulse would only be summed with however fast the body
	// was already falling, which for a long drop is about what the impulse is worth: the two cancel
	// and the body settles into the pad. Setting it throws every body the same way, whatever its
	// mass and whatever it arrived with.
	auto launchVelocityY = baseGravityY < 0.0f ? boostLaunchSpeed : -boostLaunchSpeed;

	for (const auto& boostedBody : pendingBoosts)
	{
		if (boostedBody == nullptr)
			continue;

		boostedBody->SetVelocity(Vector2F(RandomRange(-BOOST_DRIFT, BOOST_DRIFT), launchVelocityY));
	}

	pendingBoosts.clear();

	if (bodiesText == nullptr || gravityText == nullptr)
		return;

	auto gravityY = physicsEngine != nullptr ? physicsEngine->GetGravity().y : 0.0f;

	bodiesText->SetText(std::to_string(bodies.size()) + " / " + std::to_string(MAX_BODIES));
	gravityText->SetText(FormatOneDecimal(gravityY) + " m/s2");
}