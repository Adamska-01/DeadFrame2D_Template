#include "Blueprints/ExampleBlueprint.h"
#include "Constants/Paths/AppPaths.h"
#include "Data/PlayerSettingsIO.h"
#include "Scenes/BlueprintShowcaseScene.h"
#include "Scenes/ExampleScene.h"
#include "Scenes/InputShowcaseScene.h"
#include "Scenes/ParticleShowcaseScene.h"
#include "Scenes/PhysicsShowcaseScene.h"
#include "Scenes/SettingsScene.h"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <Constants/Paths/ResourcePaths.h>
#include <Constants/Rendering/DefaultSortOrders.h>
#include <Core/Context/Systems/Graphics/TextureManager.h>
#include <Core/Context/Systems/Physics/PhysicsEngine2D.h>
#include <Core/Context/Systems/Rendering/Renderer.h>
#include <Core/Math/Color.h>
#include <Core/Math/Vector2.h>
#include <Core/Services/Events/EventManager.h>
#include <cstdint>
#include <Data/Components/Collision/PhysicsMaterial.h>
#include <Data/Components/Particles/ParticlePresets.h>
#include <Data/Components/Physics/BodyDefinition2D.h>
#include <Data/Components/Physics/BodyType2D.h>
#include <Data/Components/UI/Layout/UIAnchor.h>
#include <Data/Systems/UI/UIPseudoClass.h>
#include <Engine/Blueprints/UI/ButtonBlueprint.h>
#include <Engine/ECS/Component/Collisions/BoxCollider2D.h>
#include <Engine/ECS/Component/Collisions/CircleCollider2D.h>
#include <Engine/ECS/Component/Input/PlayerInput.h>
#include <Engine/ECS/Component/Particles/ParticleEmitter.h>
#include <Engine/ECS/Component/Physics/RigidBody2D.h>
#include <Engine/ECS/Component/Rendering/Camera/Camera.h>
#include <Engine/ECS/Component/Rendering/SpriteRenderer.h>
#include <Engine/ECS/Component/Transform.h>
#include <Engine/ECS/Component/UI/Canvas.h>
#include <Engine/ECS/Component/UI/Image.h>
#include <Engine/ECS/Component/UI/RectTransform.h>
#include <Engine/ECS/Component/UI/UINavigator.h>
#include <Engine/ECS/System/Scene/SceneManager.h>
#include <string>
#include <vector>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Data;
using namespace DF2D::Constants;


namespace
{
	constexpr std::string_view PARTICLE_TEXTURE = "App/Assets/Particles/dot.png";

	// --- Page, in canvas units, laid out for a 1080 high canvas and centred on any other ----------
	constexpr float PAGE_HEIGHT = 1080.0f;
	constexpr float LOGO_TOP = 44.0f;
	constexpr float LOGO_WIDTH = 600.0f;
	constexpr float SUBTITLE_TOP = 190.0f;
	constexpr float CONTENT_TOP = 250.0f;
	constexpr float LIST_WIDTH = 420.0f;
	constexpr float COLUMN_GAP = 32.0f;
	constexpr float PREVIEW_WIDTH = 1052.0f;
	constexpr float PREVIEW_HEIGHT = 560.0f;
	constexpr float DETAILS_HEIGHT = 140.0f;
	constexpr float CONTENT_HEIGHT = PREVIEW_HEIGHT + DETAILS_HEIGHT;
	constexpr float ROW_HEIGHT = 52.0f;
	constexpr float ROW_GAP = 8.0f;
	constexpr float BUTTON_HEIGHT = 56.0f;
	constexpr float BUTTON_GAP = 8.0f;
	constexpr float HINT_TOP = 990.0f;

	/** @brief Rows that fit above Settings and Quit. More than this needs a scrolling list. */
	constexpr size_t MAX_ROWS = 10;

	// --- Previews, in render-target pixels -------------------------------------------------------
	constexpr float FLOOR_INSET = 32.0f;
	constexpr float WALL_THICKNESS = 24.0f;
	constexpr int BODY_SIZE = 48;
	constexpr int BODY_COUNT = 14;
	constexpr float DROP_INTERVAL = 0.6f;
	constexpr int BLUEPRINT_DRAW_SIZE = 120;

	const Color TEXT_COLOR{ 0xe8, 0xe8, 0xec, 255 };
	const Color MUTED_COLOR{ 0x9a, 0x9a, 0xa4, 255 };
	const Color DIM_COLOR{ 0x6a, 0x6a, 0x74, 255 };
	const Color ACCENT_COLOR{ 0xe0, 0xa0, 0x30, 255 };

	const Color BACKDROP_COLOR{ 0x08, 0x08, 0x0a, 255 };
	const Color DOT_COLOR{ 0x1c, 0x1c, 0x22, 255 };
	const Color WINDOW_COLOR{ 0x0e, 0x0f, 0x13, 255 };
	const Color EDGE_COLOR{ 0x33, 0x33, 0x3d, 255 };
	const Color GRID_COLOR{ 0x1a, 0x1c, 0x23, 255 };
	const Color FLOOR_COLOR{ 0x44, 0x44, 0x4e, 255 };
	const Color BOX_COLOR{ 0x3a, 0x3a, 0x44, 255 };
	const Color BOX_BORDER_COLOR{ 0xc8, 0xc8, 0xd0, 255 };


	Color Mix(const Color& from, const Color& to, float amount)
	{
		auto channel = [amount](uint8_t a, uint8_t b)
		{
			return static_cast<uint8_t>(std::lround(a + (b - a) * amount));
		};

		return Color{ channel(from.r, to.r), channel(from.g, to.g), channel(from.b, to.b), 255 };
	}

	void PutPixel(std::vector<uint8_t>& pixels, int width, int x, int y, const Color& color)
	{
		auto offset = static_cast<size_t>(y * width + x) * 4;

		pixels[offset + 0] = color.r;
		pixels[offset + 1] = color.g;
		pixels[offset + 2] = color.b;
		pixels[offset + 3] = color.a;
	}

	/** @brief A soft-edged disc, or a bordered square. */
	std::vector<uint8_t> BuildBodyPixels(bool isBall)
	{
		std::vector<uint8_t> pixels(static_cast<size_t>(BODY_SIZE) * BODY_SIZE * 4, 0);

		auto radius = BODY_SIZE * 0.5f;

		for (auto y = 0; y < BODY_SIZE; ++y)
		{
			for (auto x = 0; x < BODY_SIZE; ++x)
			{
				if (!isBall)
				{
					auto isBorder = x < 2 || y < 2 || x >= BODY_SIZE - 2 || y >= BODY_SIZE - 2;

					PutPixel(pixels, BODY_SIZE, x, y, isBorder ? BOX_BORDER_COLOR : BOX_COLOR);

					continue;
				}

				// One pixel of falloff at the rim, or the disc's edge is a staircase
				auto coverage = std::clamp(radius - std::hypot(x + 0.5f - radius, y + 0.5f - radius), 0.0f, 1.0f);
				auto color = ACCENT_COLOR;
				color.a = static_cast<uint8_t>(coverage * 255.0f);

				PutPixel(pixels, BODY_SIZE, x, y, color);
			}
		}

		return pixels;
	}

	/** @brief A key cap for the input preview, amber while held. */
	std::vector<uint8_t> BuildKeyPixels(bool isLit)
	{
		std::vector<uint8_t> pixels(static_cast<size_t>(BODY_SIZE) * BODY_SIZE * 4, 0);

		for (auto y = 0; y < BODY_SIZE; ++y)
		{
			for (auto x = 0; x < BODY_SIZE; ++x)
			{
				auto isBorder = x < 2 || y < 2 || x >= BODY_SIZE - 2 || y >= BODY_SIZE - 2;

				PutPixel(pixels, BODY_SIZE, x, y, isLit ? ACCENT_COLOR : isBorder ? FLOOR_COLOR : BOX_COLOR);
			}
		}

		return pixels;
	}

	/** @brief A GameObject placed in the world under a preview's root, which sits at the origin. */
	ObjectHandle<GameObject> CreatePreviewObject(const ObjectHandle<GameObject>& root, const Vector2F& position)
	{
		auto object = GameObject::Instantiate<GameObject>();
		object->SetParent(root);
		object->GetTransform()->SetWorldPosition(position);

		return object;
	}

	/** @brief A fixed wall of the physics preview. It has no sprite: the window draws the floor. */
	void CreateWall(const ObjectHandle<GameObject>& root, const Vector2F& position, const Vector2F& size)
	{
		auto wallObject = CreatePreviewObject(root, position);

		wallObject->AddComponent<RigidBody2D>(BodyDefinition2D{ .position = position, .type = BodyType2D::Static });
		wallObject->AddComponent<BoxCollider2D>(size);
	}

	/** @brief One line of text, placed from its parent's top-left corner. */
	ComponentHandle<Text> CreateCaption(
		const ObjectHandle<GameObject>& parent,
		const std::string& value,
		const Vector2F& position,
		const Vector2F& size,
		float fontSize,
		const Color& color,
		TextAlignment alignment)
	{
		auto captionObject = GameObject::Instantiate<GameObject>();
		captionObject->SetParent(parent);

		auto rect = captionObject->AddComponent<RectTransform>();
		rect->SetAnchorPreset(UIAnchor::TOP_LEFT);
		rect->SetAnchoredPosition(position);
		rect->SetSizeDelta(size);

		auto text = captionObject->AddComponent<Text>();
		text->SetText(value);
		text->SetFontSize(fontSize);
		text->SetAlignment(alignment);
		text->SetWordWrap(false);
		text->SetColor(color);

		return text;
	}
}


void ExampleScene::CreateShowcases()
{
	// --- Particles: the Fire preset, sized up for the window ---
	showcases.push_back(Showcase
	{
		.name = "Particles",
		.description = "Five built-in presets: fire, smoke, sparks, explosion and dust.",
		.open = []() { SceneManager::LoadScene<ParticleShowcaseScene>(); },
		.preview = [](const ObjectHandle<GameObject>& root, const Area& area) -> PreviewUpdate
		{
			auto properties = ParticlePresets::Fire(PARTICLE_TEXTURE);
			properties.startSizeMin *= 13.0f;
			properties.startSizeMax *= 13.0f;
			properties.shapeSize *= 13.0f;
			properties.startSpeedMin *= 9.0f;
			properties.startSpeedMax *= 9.0f;
			properties.gravity *= 9.0f;
			properties.emissionRate *= 2.5f;
			properties.maxParticles *= 8;

			CreatePreviewObject(root, { area.left + area.width * 0.5f, area.top + area.height - FLOOR_INSET * 3.0f })
				->AddComponent<ParticleEmitter>(properties);

			return {};
		},
		.paint = [](int x, int y, int width, int height)
		{
			auto reach = std::hypot((x - width * 0.5f) / 320.0f, (y - (height - FLOOR_INSET * 2.0f)) / 220.0f);

			return reach < 1.0f
				? Mix(WINDOW_COLOR, ACCENT_COLOR, (1.0f - reach) * (1.0f - reach) * 0.35f)
				: WINDOW_COLOR;
		}
	});

	// --- Blueprints: three instances of the same type, out of step ---
	showcases.push_back(Showcase
	{
		.name = "Blueprints",
		.description = "Reusable GameObject types, built from components and tuned live.",
		.open = []() { SceneManager::LoadScene<BlueprintShowcaseScene>(); },
		.preview = [](const ObjectHandle<GameObject>& root, const Area& area) -> PreviewUpdate
		{
			for (auto i = 0; i < 3; ++i)
			{
				auto blueprint = GameObject::Instantiate<ExampleBlueprint>(
					Vector2F(area.left + area.width * (0.25f + 0.25f * i), area.top + area.height * 0.5f),
					0.9f * i);
				blueprint->SetParent(root);
				blueprint->GetMotion()->SetAmplitude(90.0f);

				if (auto sprite = blueprint->GetComponent<SpriteRenderer>(); sprite != nullptr)
				{
					sprite->SetDrawSize(Vector2I(BLUEPRINT_DRAW_SIZE, BLUEPRINT_DRAW_SIZE));
				}
			}

			return {};
		},
		.paint = [](int x, int y, int width, int height)
		{
			return (x - width / 2) % 32 == 0 || (y - height / 2) % 32 == 0 ? GRID_COLOR : WINDOW_COLOR;
		}
	});

	// --- Physics: a walled window with boxes and balls dropping into it ---
	std::string ballTexture;
	std::string boxTexture;

	if (auto* textureManager = SceneManager::GetCoreContext().textureManager; textureManager != nullptr)
	{
		ballTexture = textureManager->RegisterGeneratedTexture(BuildBodyPixels(true), Vector2I(BODY_SIZE, BODY_SIZE));
		boxTexture = textureManager->RegisterGeneratedTexture(BuildBodyPixels(false), Vector2I(BODY_SIZE, BODY_SIZE));
	}

	showcases.push_back(Showcase
	{
		.name = "Physics",
		.description = "Box2D bodies and colliders: drop, bounce and launch them.",
		.open = []() { SceneManager::LoadScene<PhysicsShowcaseScene>(); },
		.preview = [ballTexture, boxTexture](const ObjectHandle<GameObject>& root, const Area& area) -> PreviewUpdate
		{
			auto centerX = area.left + area.width * 0.5f;
			auto centerY = area.top + area.height * 0.5f;

			// Floor, ceiling and sides, all just outside what is visible
			CreateWall(root, { centerX, area.top + area.height - FLOOR_INSET + WALL_THICKNESS * 0.5f }, { area.width, WALL_THICKNESS });
			CreateWall(root, { centerX, area.top - WALL_THICKNESS * 0.5f }, { area.width, WALL_THICKNESS });
			CreateWall(root, { area.left - WALL_THICKNESS * 0.5f, centerY }, { WALL_THICKNESS, area.height });
			CreateWall(root, { area.left + area.width + WALL_THICKNESS * 0.5f, centerY }, { WALL_THICKNESS, area.height });

			auto material = PhysicsMaterial();
			material.restitution = 0.35f;

			std::vector<ObjectHandle<GameObject>> bodies;

			for (auto i = 0; i < BODY_COUNT; ++i)
			{
				auto isBall = i % 2 == 0;

				// Staggered across the window and up it, so they arrive one after another
				auto position = Vector2F(
					area.left + area.width * (0.12f + 0.125f * (i % 7)) + (i / 7) * 20.0f,
					area.top + BODY_SIZE + (i / 7) * 120.0f + (i % 3) * 40.0f);

				auto bodyObject = CreatePreviewObject(root, position);
				bodyObject->GetTransform()->SetWorldRotation(17.0f * i);
				bodyObject->AddComponent<RigidBody2D>(BodyDefinition2D{ .position = position, .type = BodyType2D::Dynamic });

				if (isBall)
				{
					bodyObject->AddComponent<CircleCollider2D>(BODY_SIZE * 0.5f, Vector2F::Zero, material);
				}
				else
				{
					bodyObject->AddComponent<BoxCollider2D>(Vector2F(BODY_SIZE, BODY_SIZE), Vector2F::Zero, 0.0f, material);
				}

				bodyObject->AddComponent<SpriteRenderer>(isBall ? ballTexture : boxTexture)
					->SetDrawSize(Vector2I(BODY_SIZE, BODY_SIZE));

				bodies.push_back(bodyObject);
			}

			// Keeps it going: the oldest body goes back to the top every so often
			return [bodies, area, timer = 0.0f, next = size_t{ 0 }](float deltaTime) mutable
			{
				timer += deltaTime;

				if (timer < DROP_INTERVAL)
					return;

				timer = 0.0f;

				auto bodyObject = bodies[next];
				next = (next + 1) % bodies.size();

				if (bodyObject == nullptr)
					return;

				// Moving the transform is enough: the rigid body picks the change up after this update
				bodyObject->GetTransform()->SetWorldPosition({
					area.left + area.width * (0.15f + 0.1f * static_cast<float>(next % 8)),
					area.top + BODY_SIZE });

				// A push as well as a move: a sleeping body would otherwise hang where it was put
				if (auto body = bodyObject->GetComponent<RigidBody2D>(); body != nullptr)
				{
					body->SetVelocity({ 0.0f, 1.0f });
				}
			};
		},
		.paint = [](int, int y, int, int height)
		{
			auto floorY = height - static_cast<int>(FLOOR_INSET);

			return y >= floorY && y < floorY + 3 ? FLOOR_COLOR : WINDOW_COLOR;
		}
	});

	// --- Input: an orb steered round a square by four keys that light as they would be held ---
	std::string keyTexture;
	std::string litKeyTexture;
	std::string orbTexture;

	if (auto* textureManager = SceneManager::GetCoreContext().textureManager; textureManager != nullptr)
	{
		keyTexture = textureManager->RegisterGeneratedTexture(BuildKeyPixels(false), Vector2I(BODY_SIZE, BODY_SIZE));
		litKeyTexture = textureManager->RegisterGeneratedTexture(BuildKeyPixels(true), Vector2I(BODY_SIZE, BODY_SIZE));
		orbTexture = textureManager->RegisterGeneratedTexture(BuildBodyPixels(true), Vector2I(BODY_SIZE, BODY_SIZE));
	}

	showcases.push_back(Showcase
	{
		.name = "Input",
		.description = "Keyboard, mouse and controller in one playground.",
		.open = []() { SceneManager::LoadScene<InputShowcaseScene>(); },
		.preview = [keyTexture, litKeyTexture, orbTexture](const ObjectHandle<GameObject>& root, const Area& area) -> PreviewUpdate
		{
			auto createSprite = [&root](const std::string& texture, const Vector2F& position)
			{
				auto sprite = CreatePreviewObject(root, position)->AddComponent<SpriteRenderer>(texture);
				sprite->SetDrawSize(Vector2I(BODY_SIZE, BODY_SIZE));

				return sprite;
			};

			// Keys in the order the orb uses them: up, right, down, left
			auto keyboard = Vector2F(area.left + area.width * 0.25f, area.top + area.height * 0.55f);
			auto step = BODY_SIZE * 1.15f;

			std::vector<ComponentHandle<SpriteRenderer>> keys
			{
				createSprite(keyTexture, keyboard + Vector2F(0.0f, -step)),
				createSprite(keyTexture, keyboard + Vector2F(step, 0.0f)),
				createSprite(keyTexture, keyboard),
				createSprite(keyTexture, keyboard + Vector2F(-step, 0.0f))
			};

			auto center = Vector2F(area.left + area.width * 0.67f, area.top + area.height * 0.5f);
			auto reach = area.height * 0.25f;
			auto orb = createSprite(orbTexture, center + Vector2F(-reach, reach))->GetGameObject();

			auto trail = ParticlePresets::Fire(PARTICLE_TEXTURE);
			trail.shapeSize = Vector2F::Zero;
			trail.gravity = Vector2F::Zero;
			trail.startSpeedMin = 0.0f;
			trail.startSpeedMax = 12.0f;
			trail.startSizeMin = 18.0f;
			trail.startSizeMax = 26.0f;
			trail.emissionRate = 60.0f;
			trail.maxParticles = 200;

			auto emitter = CreatePreviewObject(root, center + Vector2F(-reach, reach))->AddComponent<ParticleEmitter>(trail)->GetGameObject();

			return [keys, orb, emitter, center, reach, keyTexture, litKeyTexture, time = 0.0f, held = -1](float deltaTime) mutable
			{
				constexpr float SIDE_SECONDS = 0.9f;

				time = std::fmod(time + deltaTime, SIDE_SECONDS * 4.0f);

				auto side = static_cast<int>(time / SIDE_SECONDS) % 4;
				auto along = time / SIDE_SECONDS - side;
				along = along * along * (3.0f - 2.0f * along);

				// Corners in turn, starting bottom left so the first move is up
				const Vector2F corners[] = { { -1.0f, 1.0f }, { -1.0f, -1.0f }, { 1.0f, -1.0f }, { 1.0f, 1.0f } };
				auto position = center + (corners[side] + (corners[(side + 1) % 4] - corners[side]) * along) * reach;

				if (orb != nullptr)
					orb->GetTransform()->SetWorldPosition(position);

				if (emitter != nullptr)
					emitter->GetTransform()->SetWorldPosition(position);

				if (side == held)
					return;

				held = side;

				for (auto i = 0; i < static_cast<int>(keys.size()); ++i)
				{
					if (keys[i] != nullptr)
						keys[i]->LoadSprite(i == side ? litKeyTexture : keyTexture);
				}
			};
		},
		.paint = [](int x, int y, int, int)
		{
			return x % 36 < 2 && y % 36 < 2 ? EDGE_COLOR : WINDOW_COLOR;
		}
	});

	assert(showcases.size() <= MAX_ROWS);
}

void ExampleScene::CreateBackdrop()
{
	auto* textureManager = SceneManager::GetCoreContext().textureManager;

	if (textureManager == nullptr)
		return;

	auto size = Vector2I(static_cast<int>(targetSize.x), static_cast<int>(targetSize.y));

	std::vector<uint8_t> pixels(static_cast<size_t>(size.x) * static_cast<size_t>(size.y) * 4);

	for (auto y = 0; y < size.y; ++y)
	{
		for (auto x = 0; x < size.x; ++x)
		{
			auto color = x % 32 < 2 && y % 32 < 2 ? DOT_COLOR : BACKDROP_COLOR;

			PutPixel(pixels, size.x, x, y, color);
		}
	}

	auto backdropObject = GameObject::Instantiate<GameObject>();

	auto sprite = backdropObject->AddComponent<SpriteRenderer>(textureManager->RegisterGeneratedTexture(pixels, size));
	sprite->SetDrawSize(size);
	sprite->SetSortOrder(sprite->GetSortOrder() - 10);

	// One window picture per showcase, painted now so switching between them costs nothing
	auto windowSize = Vector2I(static_cast<int>(previewArea.width), static_cast<int>(previewArea.height));

	for (auto& showcase : showcases)
	{
		std::vector<uint8_t> windowPixels(static_cast<size_t>(windowSize.x) * static_cast<size_t>(windowSize.y) * 4);

		for (auto y = 0; y < windowSize.y; ++y)
		{
			for (auto x = 0; x < windowSize.x; ++x)
			{
				auto isEdge = x == 0 || y == 0 || x == windowSize.x - 1;
				auto color = showcase.paint ? showcase.paint(x, y, windowSize.x, windowSize.y) : WINDOW_COLOR;

				PutPixel(windowPixels, windowSize.x, x, y, isEdge ? EDGE_COLOR : color);
			}
		}

		showcase.windowTexture = textureManager->RegisterGeneratedTexture(windowPixels, windowSize);
	}
}

void ExampleScene::CreateAmbience()
{
	auto motes = ParticleEmitterProperties
	{
		.texturePath = PARTICLE_TEXTURE,
		.emissionRate = 9.0f,
		.burstCount = 0,
		.maxParticles = 120,
		.shape = EmitterShape::BOX,
		.shapeSize = targetSize * 0.5f,
		.directionAngle = -90.0f,
		.directionSpread = 40.0f,
		.startSpeedMin = 8.0f,
		.startSpeedMax = 26.0f,
		.lifetimeMin = 4.0f,
		.lifetimeMax = 9.0f,
		.startSizeMin = 3.0f,
		.startSizeMax = 9.0f,
		.startColor = Color{ 0xe0, 0xa0, 0x30, 110 },
		.endColor = Color{ 0xe0, 0xa0, 0x30, 0 },
		.blendMode = BlendMode::ADDITIVE,

		// Just above the backdrop, behind the preview window
		.sortOrder = DefaultSortOrders::SPRITE_RENDERER - 9
	};

	GameObject::Instantiate<GameObject>()->AddComponent<ParticleEmitter>(motes);
}

void ExampleScene::CreateHeader(const ObjectHandle<GameObject>& canvasObject)
{
	auto pageTop = (canvasSize.y - PAGE_HEIGHT) * 0.5f;

	// Size the title from the texture's aspect ratio to avoid stretching if the source image changes.
	const auto& TITLE_SPRITE_PATH = Paths::Files::SPLASH_SCREEN;

	auto* textureManager = SceneManager::GetCoreContext().textureManager;
	auto titleTextureSize = textureManager->GetTextureSize(textureManager->LoadTexture(TITLE_SPRITE_PATH));

	// Falls back to 16:9 if the texture failed to load, so a missing file shrinks the title to nothing
	// rather than dividing by zero.
	auto titleHeight = titleTextureSize.x > 0
		? LOGO_WIDTH * static_cast<float>(titleTextureSize.y) / static_cast<float>(titleTextureSize.x)
		: LOGO_WIDTH * (9.0f / 16.0f);

	auto titleObject = GameObject::Instantiate<GameObject>();
	titleObject->SetParent(canvasObject);

	auto titleRect = titleObject->AddComponent<RectTransform>();
	titleRect->SetAnchorPreset(UIAnchor::TOP_CENTER);
	titleRect->SetAnchoredPosition(Vector2F(0.0f, pageTop + LOGO_TOP));
	titleRect->SetSizeDelta(Vector2F(LOGO_WIDTH, titleHeight));

	// Drawn at about half its size, which the default sampling would turn into stair steps
	textureManager->SetTextureFilter(textureManager->LoadTexture(TITLE_SPRITE_PATH), TextureFilter::LINEAR);

	titleObject->AddComponent<Image>()->SetSprite(TITLE_SPRITE_PATH);

	CreateCaption(canvasObject, "Pick a scene to see what the engine can do.",
		{ 0.0f, pageTop + SUBTITLE_TOP }, { canvasSize.x, 28.0f }, 20.0f, TEXT_COLOR, TextAlignment::CENTER);

	CreateCaption(canvasObject, "The preview is running live.  Mouse, keyboard or controller.",
		{ 0.0f, pageTop + HINT_TOP }, { canvasSize.x, 20.0f }, 15.0f, DIM_COLOR, TextAlignment::CENTER);
}

void ExampleScene::CreateDetails(const ObjectHandle<GameObject>& canvasObject)
{
	auto left = (canvasSize.x - LIST_WIDTH - COLUMN_GAP - PREVIEW_WIDTH) * 0.5f + LIST_WIDTH + COLUMN_GAP;
	auto top = (canvasSize.y - PAGE_HEIGHT) * 0.5f + CONTENT_TOP;

	auto detailsObject = GameObject::Instantiate<GameObject>();
	detailsObject->SetParent(canvasObject);

	auto detailsRect = detailsObject->AddComponent<RectTransform>();
	detailsRect->SetAnchorPreset(UIAnchor::TOP_LEFT);
	detailsRect->SetAnchoredPosition({ left, top + PREVIEW_HEIGHT });
	detailsRect->SetSizeDelta({ PREVIEW_WIDTH, DETAILS_HEIGHT });
	detailsRect->AddClass("showcase-details");
	detailsObject->AddComponent<Image>();

	titleText = CreateCaption(detailsObject, "",
		{ 32.0f, 30.0f }, { PREVIEW_WIDTH - 64.0f, 36.0f }, 30.0f, TEXT_COLOR, TextAlignment::LEFT);
	titleText->GetGameObject()->GetComponent<RectTransform>()->AddClass("title");

	descriptionText = CreateCaption(detailsObject, "",
		{ 32.0f, 86.0f }, { PREVIEW_WIDTH - 64.0f, 24.0f }, 18.0f, MUTED_COLOR, TextAlignment::LEFT);

	// Only has words for a showcase that has no preview yet
	placeholderText = CreateCaption(canvasObject, "",
		{ left, top + PREVIEW_HEIGHT * 0.5f }, { PREVIEW_WIDTH, 24.0f }, 18.0f, DIM_COLOR, TextAlignment::CENTER);
}

ComponentHandle<Button> ExampleScene::CreateMenuButton(
	const ObjectHandle<GameObject>& parent,
	const std::string& text,
	const Vector2F& position,
	const Vector2F& size)
{
	auto buttonObject = GameObject::Instantiate<ButtonBlueprint>(text, UIAnchor::TOP_LEFT, position, size);
	buttonObject->SetParent(parent);

	return buttonObject->GetButton();
}

void ExampleScene::Select(int index)
{
	if (index == selected)
		return;

	selected = index;

	for (size_t i = 0; i < rows.size(); ++i)
	{
		rows[i]->SetClass("selected", static_cast<int>(i) == selected);
	}

	const auto& showcase = showcases[static_cast<size_t>(selected)];

	titleText->SetText(showcase.name);
	descriptionText->SetText(showcase.description);
	placeholderText->SetText(showcase.preview ? "" : "No preview yet");

	// Let go of the old preview's handles before its objects go
	previewUpdate = {};

	if (previewRoot != nullptr)
	{
		previewRoot->Destroy();
	}

	previewRoot = GameObject::Instantiate<GameObject>();

	auto windowObject = CreatePreviewObject(previewRoot,
		{ previewArea.left + previewArea.width * 0.5f, previewArea.top + previewArea.height * 0.5f });

	auto window = windowObject->AddComponent<SpriteRenderer>(showcase.windowTexture);
	window->SetDrawSize(Vector2I(static_cast<int>(previewArea.width), static_cast<int>(previewArea.height)));
	window->SetSortOrder(window->GetSortOrder() - 8);

	if (showcase.preview)
	{
		previewUpdate = showcase.preview(previewRoot, previewArea);
	}
}

void ExampleScene::Enter()
{
	auto coreContext = SceneManager::GetCoreContext();

	PlayerSettingsIO::Apply(coreContext, PlayerSettingsIO::Load());

	if (auto* physicsEngine = coreContext.physicsEngine; physicsEngine != nullptr)
	{
		// The physics engine outlives scenes, and the Physics showcase changes both of these. The
		// preview wants the gravity the application started with, and no debug outlines.
		static const auto defaultGravity = physicsEngine->GetGravity();

		physicsEngine->SetGravity(defaultGravity);
		physicsEngine->SetDebugDrawEnabled(false);
	}

	// Camera (without one, nothing will render!)
	auto cameraObj = GameObject::Instantiate<GameObject>();
	cameraObj->AddComponent<Camera>();

	// Canvas: the root of the UI tree.
	auto canvasObject = GameObject::Instantiate<GameObject>();
	auto canvas = canvasObject->AddComponent<Canvas>();
	canvas->LoadStyleSheet(std::string(Constants::Paths::Files::THEME_STYLESHEET));
	canvas->LoadStyleSheet(std::string(Constants::Paths::Files::EXAMPLE_STYLESHEET));
	canvas->LoadStyleSheet(std::string(Constants::Paths::Files::MENU_STYLESHEET));

	// The canvas has not been initialised yet, so this works out the scale factor it will arrive at.
	auto target = coreContext.renderer->GetResolutionTarget();
	auto reference = canvas->GetReferenceResolution();

	uiScale = std::sqrt(
		(static_cast<float>(target.x) / static_cast<float>(reference.x))
		* (static_cast<float>(target.y) / static_cast<float>(reference.y)));

	targetSize = Vector2F(static_cast<float>(target.x), static_cast<float>(target.y));
	canvasSize = targetSize * (1.0f / uiScale);

	auto left = (canvasSize.x - LIST_WIDTH - COLUMN_GAP - PREVIEW_WIDTH) * 0.5f;
	auto top = (canvasSize.y - PAGE_HEIGHT) * 0.5f + CONTENT_TOP;

	// The window is world sprites behind the canvas, so its area is worked out in world coordinates
	previewArea = Area
	{
		.left = std::round((left + LIST_WIDTH + COLUMN_GAP) * uiScale - targetSize.x * 0.5f),
		.top = std::round(top * uiScale - targetSize.y * 0.5f),
		.width = std::round(PREVIEW_WIDTH * uiScale),
		.height = std::round(PREVIEW_HEIGHT * uiScale)
	};

	CreateShowcases();
	CreateBackdrop();
	CreateAmbience();
	CreateHeader(canvasObject);
	CreateDetails(canvasObject);

	for (size_t i = 0; i < showcases.size(); ++i)
	{
		auto row = CreateMenuButton(canvasObject, showcases[i].name,
			{ left, top + (ROW_HEIGHT + ROW_GAP) * i }, { LIST_WIDTH, ROW_HEIGHT });
		row->GetGameObject()->GetComponent<RectTransform>()->AddClass("showcase-row");
		row->OnClick.AddHandle(row, showcases[i].open);

		rows.push_back(row);
	}

	auto buttonSize = Vector2F((LIST_WIDTH - BUTTON_GAP) * 0.5f, BUTTON_HEIGHT);
	auto buttonTop = top + CONTENT_HEIGHT - BUTTON_HEIGHT;

	auto settingsButton = CreateMenuButton(canvasObject, "Settings", { left, buttonTop }, buttonSize);
	settingsButton->OnClick.AddHandle(settingsButton, []() { SceneManager::LoadScene<SettingsScene>(); });

	auto quitButton = CreateMenuButton(canvasObject, "Quit", { left + buttonSize.x + BUTTON_GAP, buttonTop }, buttonSize);
	quitButton->OnClick.AddHandle(quitButton, []() { SceneManager::GetServiceContext().eventManager->RequestQuit(); });

	// Add input and navigation so the UI can be controlled with a keyboard or controller.
	canvasObject->AddComponent<PlayerInput>("Player1");

	auto navigator = canvasObject->AddComponent<UINavigator>();

	if (!rows.empty())
	{
		navigator->SetFirstSelected(rows.front());
	}
}

void ExampleScene::Update(float deltaTime)
{
	Scene::Update(deltaTime);

	// The navigator asks for this too, but as the row's element is created, and the request can be lost
	// while the tree is still being put together. By the first update it has been.
	if (selected < 0 && !rows.empty())
	{
		rows.front()->Focus();
	}

	auto hovered = -1;
	auto focused = -1;

	for (size_t i = 0; i < rows.size(); ++i)
	{
		if (rows[i]->HasState(UIPseudoClass::HOVER))
			hovered = static_cast<int>(i);

		if (rows[i]->HasState(UIPseudoClass::FOCUS))
			focused = static_cast<int>(i);
	}

	// Whichever of pointer and focus moved last decides. Leaving the list, for Settings say, keeps the
	// preview that was showing.
	auto wanted = selected < 0 && !rows.empty() ? 0 : selected;

	if (focused != lastFocused && focused >= 0)
		wanted = focused;

	if (hovered != lastHovered && hovered >= 0)
		wanted = hovered;

	lastHovered = hovered;
	lastFocused = focused;

	if (wanted >= 0)
	{
		Select(wanted);
	}
	if (previewUpdate)
	{
		previewUpdate(deltaTime);
	}
}