#include "Builders/Physics/PhysicsLevelBuilder.h"
#include "Builders/Physics/PhysicsSprites.h"
#include "Constants/Physics/PhysicsShowcaseSizes.h"
#include "Utilities/Scene/SceneSetup.h"
#include <Data/Components/Collision/PhysicsMaterial.h>
#include <Data/Components/Physics/BodyDefinition2D.h>
#include <Data/Components/Physics/BodyType2D.h>
#include <Engine/ECS/Component/Collisions/BoxCollider2D.h>
#include <Engine/ECS/Component/Physics/RigidBody2D.h>
#include <Engine/ECS/Component/Transform.h>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Data;
using namespace Constants::PhysicsShowcaseSizes;


namespace
{
	constexpr float RAMP_THICKNESS = 16.0f;

	constexpr float RAMP_ANGLE_DEGREES = 18.0f;

	/** @brief Behind the bodies. */
	constexpr int LEVEL_SORT_OFFSET = -2;

	constexpr int PAD_SORT_OFFSET = -1;

	// Narrow, so bodies still have room to pile up
	const Vector2F BOOST_PAD_SIZE{ 180.0f, 26.0f };


	/** @brief A static box with a matching collider. */
	ObjectHandle<GameObject> CreateStaticBox(const Vector2F& position, const Vector2F& size, float rotationDegrees = 0.0f)
	{
		// Set the position first, because the body reads it when added
		auto box = SceneSetup::CreateObject(position);
		box->GetTransform()->SetWorldRotation(rotationDegrees);
		box->AddComponent<RigidBody2D>(BodyDefinition2D{ .position = position, .type = BodyType2D::Static });
		box->AddComponent<BoxCollider2D>(size);

		return box;
	}

	void CreateRamp(const Vector2F& position, const Vector2F& size, float rotationDegrees)
	{
		auto ramp = CreateStaticBox(position, size, rotationDegrees);
		auto spriteSize = Vector2I(static_cast<int>(size.x), static_cast<int>(size.y));

		SceneSetup::AddSprite(ramp, PhysicsSprites::Slab(spriteSize), spriteSize, LEVEL_SORT_OFFSET);
	}
}


namespace PhysicsLevelBuilder
{
	void CreatePen(const PlayArea& playArea)
	{
		auto floorWidth = playArea.halfWidth * 2.0f + WALL_THICKNESS * 2.0f;
		auto wallHeight = playArea.floorY - playArea.topY;
		auto wallCenterY = (playArea.floorY + playArea.topY) * 0.5f;
		auto wallOffsetX = playArea.halfWidth + WALL_THICKNESS * 0.5f;

		// Colliders only. One sprite draws all four sides below.
		CreateStaticBox({ playArea.centerX, playArea.floorY + WALL_THICKNESS * 0.5f }, { floorWidth, WALL_THICKNESS });
		CreateStaticBox({ playArea.centerX, playArea.topY - WALL_THICKNESS * 0.5f }, { floorWidth, WALL_THICKNESS });
		CreateStaticBox({ playArea.centerX - wallOffsetX, wallCenterY }, { WALL_THICKNESS, wallHeight });
		CreateStaticBox({ playArea.centerX + wallOffsetX, wallCenterY }, { WALL_THICKNESS, wallHeight });

		auto frame = SceneSetup::CreateObject({ playArea.centerX, wallCenterY });
		auto frameSize = Vector2I(
			static_cast<int>(floorWidth),
			static_cast<int>(wallHeight + WALL_THICKNESS * 2.0f));

		SceneSetup::AddSprite(
			frame,
			PhysicsSprites::Frame(frameSize, static_cast<int>(WALL_THICKNESS)),
			frameSize,
			LEVEL_SORT_OFFSET);

		// Ramps make friction and bounciness visible
		auto rampSize = Vector2F(playArea.halfWidth * 0.55f, RAMP_THICKNESS);
		auto rampOffsetX = playArea.halfWidth * 0.45f;

		CreateRamp({ playArea.centerX - rampOffsetX, playArea.topY + wallHeight * 0.34f }, rampSize, -RAMP_ANGLE_DEGREES);
		CreateRamp({ playArea.centerX + rampOffsetX, playArea.topY + wallHeight * 0.58f }, rampSize, RAMP_ANGLE_DEGREES);
	}

	ComponentHandle<BoostPadComponent> CreateBoostPad(const PlayArea& playArea, float launchVelocityY)
	{
		auto position = Vector2F(playArea.centerX, playArea.floorY - BOOST_PAD_SIZE.y * 0.5f);

		auto pad = SceneSetup::CreateObject(position);
		pad->AddComponent<RigidBody2D>(BodyDefinition2D{ .position = position, .type = BodyType2D::Static });

		// A sensor detects touches but pushes nothing
		auto material = PhysicsMaterial();
		material.isSensor = true;

		auto sensor = pad->AddComponent<BoxCollider2D>(BOOST_PAD_SIZE, Vector2F::Zero, 0.0f, material);
		auto spriteSize = Vector2I(static_cast<int>(BOOST_PAD_SIZE.x), static_cast<int>(BOOST_PAD_SIZE.y));

		SceneSetup::AddSprite(pad, PhysicsSprites::BoostPad(spriteSize), spriteSize, PAD_SORT_OFFSET);

		auto boostPad = pad->AddComponent<BoostPadComponent>(launchVelocityY);
		boostPad->Watch(sensor);

		return boostPad;
	}
}