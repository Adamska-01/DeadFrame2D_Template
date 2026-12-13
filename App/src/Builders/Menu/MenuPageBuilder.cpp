#include "Builders/Menu/MenuPageBuilder.h"
#include "Constants/Paths/AppPaths.h"
#include "Constants/UI/MenuLayout.h"
#include "Constants/UI/Palette.h"
#include "Constants/UI/PreviewStyle.h"
#include "Utilities/Rendering/PixelImage.h"
#include "Utilities/Scene/SceneSetup.h"
#include "Utilities/UI/UIFactory.h"
#include <Constants/Paths/ResourcePaths.h>
#include <Constants/Rendering/DefaultSortOrders.h>
#include <Core/Context/Systems/Graphics/TextureManager.h>
#include <Data/Components/Particles/ParticleEmitterProperties.h>
#include <Engine/ECS/Component/Particles/ParticleEmitter.h>
#include <Engine/ECS/Component/UI/Image.h>
#include <Engine/ECS/System/Scene/SceneManager.h>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Data;
using namespace DF2D::Constants;
using namespace Constants::MenuLayout;
using namespace Constants::Palette;
using namespace Constants::PreviewStyle;


namespace
{
	constexpr float LOGO_TOP = 44.0f;

	constexpr float LOGO_WIDTH = 600.0f;

	constexpr float SUBTITLE_TOP = 190.0f;

	constexpr float HINT_TOP = 990.0f;

	constexpr Color BACKDROP_COLOR{ 0x08, 0x08, 0x0a, 255 };

	constexpr Color BACKDROP_DOT_COLOR{ 0x1c, 0x1c, 0x22, 255 };


	/** @brief Keeps the image's aspect ratio. */
	void CreateLogo(const ObjectHandle<GameObject>& canvasObject, float top)
	{
		const auto& spritePath = Paths::Files::SPLASH_SCREEN;

		auto* textureManager = SceneManager::GetCoreContext().textureManager;
		auto textureSize = textureManager->GetTextureSize(textureManager->LoadTexture(spritePath));

		// Use 16:9 if the texture failed to load, to avoid dividing by zero
		auto height = textureSize.x > 0
			? LOGO_WIDTH * static_cast<float>(textureSize.y) / static_cast<float>(textureSize.x)
			: LOGO_WIDTH * (9.0f / 16.0f);

		auto logo = GameObject::Instantiate<GameObject>();
		logo->SetParent(canvasObject);

		auto rect = logo->AddComponent<RectTransform>();
		rect->SetAnchorPreset(UIAnchor::TOP_CENTER);
		rect->SetAnchoredPosition(Vector2F(0.0f, top));
		rect->SetSizeDelta(Vector2F(LOGO_WIDTH, height));

		// Shown at half size, which looks jagged with default filtering
		textureManager->SetTextureFilter(textureManager->LoadTexture(spritePath), TextureFilter::LINEAR);

		logo->AddComponent<Image>()->SetSprite(spritePath);
	}

	/** @brief A preview window's painting and border. */
	std::string CreateWindowTexture(const Showcase& showcase, const Vector2I& size)
	{
		PixelImage image(size);

		for (auto y = 0; y < size.y; ++y)
		{
			for (auto x = 0; x < size.x; ++x)
			{
				if (x == 0 || y == 0 || x == size.x - 1)
				{
					image.SetPixel(x, y, EDGE_COLOR);
				}
				else
				{
					image.SetPixel(x, y, showcase.paint ? showcase.paint(x, y, size.x, size.y) : WINDOW_COLOR);
				}
			}
		}

		return image.Register();
	}
}


namespace MenuPageBuilder
{
	void CreateBackdrop(const Vector2F& targetSize)
	{
		auto size = Vector2I(static_cast<int>(targetSize.x), static_cast<int>(targetSize.y));

		PixelImage image(size);

		for (auto y = 0; y < size.y; ++y)
		{
			for (auto x = 0; x < size.x; ++x)
			{
				image.SetPixel(x, y, x % 32 < 2 && y % 32 < 2 ? BACKDROP_DOT_COLOR : BACKDROP_COLOR);
			}
		}

		SceneSetup::AddSprite(GameObject::Instantiate<GameObject>(), image.Register(), size, -10);
	}

	void PaintWindows(std::vector<Showcase>& showcases, const Vector2I& windowSize)
	{
		for (auto& showcase : showcases)
		{
			showcase.windowTexture = CreateWindowTexture(showcase, windowSize);
		}
	}

	void CreateAmbience(const Vector2F& targetSize)
	{
		auto motes = ParticleEmitterProperties
		{
			.texturePath = Constants::Paths::Files::PARTICLE_DOT,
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

			// Above the backdrop, below the preview
			.sortOrder = DefaultSortOrders::SPRITE_RENDERER - 9
		};

		GameObject::Instantiate<GameObject>()->AddComponent<ParticleEmitter>(motes);
	}

	void CreateHeader(const ObjectHandle<GameObject>& canvasObject, const Vector2F& canvasSize)
	{
		auto pageTop = (canvasSize.y - PAGE_HEIGHT) * 0.5f;

		CreateLogo(canvasObject, pageTop + LOGO_TOP);

		UIFactory::CreateLabel(canvasObject, "Pick a scene to see what the engine can do.",
			{ 0.0f, pageTop + SUBTITLE_TOP }, { canvasSize.x, 28.0f }, 20.0f, TEXT_COLOR);

		UIFactory::CreateLabel(canvasObject, "The preview is running live.  Mouse, keyboard or controller.",
			{ 0.0f, pageTop + HINT_TOP }, { canvasSize.x, 20.0f }, 15.0f, DIM_COLOR);
	}

	MenuDetails CreateDetails(const ObjectHandle<GameObject>& canvasObject, const Vector2F& canvasSize)
	{
		auto left = (canvasSize.x - LIST_WIDTH - COLUMN_GAP - PREVIEW_WIDTH) * 0.5f + LIST_WIDTH + COLUMN_GAP;
		auto top = (canvasSize.y - PAGE_HEIGHT) * 0.5f + CONTENT_TOP;

		auto box = UIFactory::CreateBox(canvasObject, { left, top + PREVIEW_HEIGHT }, { PREVIEW_WIDTH, DETAILS_HEIGHT },
			"showcase-details")->GetGameObject();

		MenuDetails details;

		details.title = UIFactory::CreateLabel(box, "", { 32.0f, 30.0f }, { PREVIEW_WIDTH - 64.0f, 36.0f },
			30.0f, TEXT_COLOR, TextAlignment::LEFT);
		details.title->GetGameObject()->GetComponent<RectTransform>()->AddClass("title");

		details.description = UIFactory::CreateLabel(box, "", { 32.0f, 86.0f }, { PREVIEW_WIDTH - 64.0f, 24.0f },
			18.0f, MUTED_COLOR, TextAlignment::LEFT);

		details.placeholder = UIFactory::CreateLabel(canvasObject, "", { left, top + PREVIEW_HEIGHT * 0.5f },
			{ PREVIEW_WIDTH, 24.0f }, 18.0f, DIM_COLOR);

		return details;
	}
}