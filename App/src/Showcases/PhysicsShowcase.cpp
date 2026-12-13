#include "Constants/UI/PreviewStyle.h"
#include "Scenes/PhysicsShowcaseScene.h"
#include "Showcases/PhysicsShowcase.h"
#include "Showcases/PreviewSprites.h"
#include "Utilities/Scene/SceneSetup.h"
#include <Data/Components/Collision/PhysicsMaterial.h>
#include <Data/Components/Physics/BodyDefinition2D.h>
#include <Data/Components/Physics/BodyType2D.h>
#include <Engine/ECS/Component/Collisions/BoxCollider2D.h>
#include <Engine/ECS/Component/Collisions/CircleCollider2D.h>
#include <Engine/ECS/Component/Physics/RigidBody2D.h>
#include <Engine/ECS/Component/Transform.h>
#include <Engine/ECS/System/Scene/SceneManager.h>
#include <vector>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Data;
using namespace Constants::PreviewStyle;


namespace
{
	constexpr float WALL_THICKNESS = 24.0f;

	constexpr int BODY_COUNT = 14;

	constexpr float DROP_INTERVAL = 0.6f;

	constexpr Color FLOOR_COLOR{ 0x44, 0x44, 0x4e, 255 };


	/** @brief Invisible wall. The window paints the floor. */
	void CreateWall(const ObjectHandle<GameObject>& root, const Vector2F& position, const Vector2F& size)
	{
		auto wall = SceneSetup::CreateObject(position, root);
		wall->AddComponent<RigidBody2D>(BodyDefinition2D{ .position = position, .type = BodyType2D::Static });
		wall->AddComponent<BoxCollider2D>(size);
	}

	/** @brief Walls just outside the view. */
	void CreateWalls(const ObjectHandle<GameObject>& root, const PreviewArea& area)
	{
		auto centerX = area.left + area.width * 0.5f;
		auto centerY = area.top + area.height * 0.5f;

		CreateWall(root, { centerX, area.top + area.height - FLOOR_INSET + WALL_THICKNESS * 0.5f }, { area.width, WALL_THICKNESS });
		CreateWall(root, { centerX, area.top - WALL_THICKNESS * 0.5f }, { area.width, WALL_THICKNESS });
		CreateWall(root, { area.left - WALL_THICKNESS * 0.5f, centerY }, { WALL_THICKNESS, area.height });
		CreateWall(root, { area.left + area.width + WALL_THICKNESS * 0.5f, centerY }, { WALL_THICKNESS, area.height });
	}

	/** @brief Alternating boxes and balls, arriving one by one. */
	std::vector<ObjectHandle<GameObject>> CreateBodies(
		const ObjectHandle<GameObject>& root,
		const PreviewArea& area,
		const std::string& ballTexture,
		const std::string& boxTexture)
	{
		auto material = PhysicsMaterial();
		material.restitution = 0.35f;

		std::vector<ObjectHandle<GameObject>> bodies;

		for (auto i = 0; i < BODY_COUNT; ++i)
		{
			auto isBall = i % 2 == 0;
			auto position = Vector2F(
				area.left + area.width * (0.12f + 0.125f * (i % 7)) + (i / 7) * 20.0f,
				area.top + BODY_SIZE + (i / 7) * 120.0f + (i % 3) * 40.0f);

			auto body = SceneSetup::CreateObject(position, root);
			body->GetTransform()->SetWorldRotation(17.0f * i);
			body->AddComponent<RigidBody2D>(BodyDefinition2D{ .position = position, .type = BodyType2D::Dynamic });

			if (isBall)
			{
				body->AddComponent<CircleCollider2D>(BODY_SIZE * 0.5f, Vector2F::Zero, material);
			}
			else
			{
				body->AddComponent<BoxCollider2D>(Vector2F(BODY_SIZE, BODY_SIZE), Vector2F::Zero, 0.0f, material);
			}

			SceneSetup::AddSprite(body, isBall ? ballTexture : boxTexture, { BODY_SIZE, BODY_SIZE });

			bodies.push_back(body);
		}

		return bodies;
	}

	/** @brief Moves the oldest body back to the top now and then. */
	Showcase::PreviewUpdate RecycleBodies(const std::vector<ObjectHandle<GameObject>>& bodies, const PreviewArea& area)
	{
		return [bodies, area, timer = 0.0f, next = size_t{ 0 }](float deltaTime) mutable
		{
			timer += deltaTime;

			if (timer < DROP_INTERVAL)
				return;

			timer = 0.0f;

			auto body = bodies[next];
			next = (next + 1) % bodies.size();

			if (body == nullptr)
				return;

			// The body follows the transform on its next update
			body->GetTransform()->SetWorldPosition({
				area.left + area.width * (0.15f + 0.1f * static_cast<float>(next % 8)),
				area.top + BODY_SIZE });

			// A push wakes a sleeping body, or it would hang there
			if (auto rigidBody = body->GetComponent<RigidBody2D>(); rigidBody != nullptr)
			{
				rigidBody->SetVelocity({ 0.0f, 1.0f });
			}
		};
	}

	Color PaintWindow(int x, int y, int width, int height)
	{
		auto floorY = height - static_cast<int>(FLOOR_INSET);

		return y >= floorY && y < floorY + 3 ? FLOOR_COLOR : WINDOW_COLOR;
	}
}


namespace PhysicsShowcase
{
	Showcase Create()
	{
		auto ballTexture = PreviewSprites::Ball();
		auto boxTexture = PreviewSprites::Box();

		return Showcase
		{
			.name = "Physics",
			.description = "Box2D bodies and colliders: drop, bounce and launch them.",
			.open = []() { SceneManager::LoadScene<PhysicsShowcaseScene>(); },
			.preview = [ballTexture, boxTexture](const ObjectHandle<GameObject>& root, const PreviewArea& area)
			{
				CreateWalls(root, area);

				return RecycleBodies(CreateBodies(root, area, ballTexture, boxTexture), area);
			},
			.paint = PaintWindow
		};
	}
}