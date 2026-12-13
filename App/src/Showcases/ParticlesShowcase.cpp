#include "Constants/Paths/AppPaths.h"
#include "Constants/UI/Palette.h"
#include "Constants/UI/PreviewStyle.h"
#include "Scenes/ParticleShowcaseScene.h"
#include "Showcases/ParticlesShowcase.h"
#include "Utilities/Math/ColorUtils.h"
#include "Utilities/Scene/SceneSetup.h"
#include <cmath>
#include <Data/Components/Particles/ParticlePresets.h>
#include <Engine/ECS/Component/Particles/ParticleEmitter.h>
#include <Engine/ECS/System/Scene/SceneManager.h>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Data;
using namespace Constants::PreviewStyle;


namespace
{
	/** @brief The Fire preset, sized up for the window. */
	Showcase::PreviewUpdate SpawnPreview(const ObjectHandle<GameObject>& root, const PreviewArea& area)
	{
		auto properties = ParticlePresets::Fire(Constants::Paths::Files::PARTICLE_DOT);
		properties.startSizeMin *= 13.0f;
		properties.startSizeMax *= 13.0f;
		properties.shapeSize *= 13.0f;
		properties.startSpeedMin *= 9.0f;
		properties.startSpeedMax *= 9.0f;
		properties.gravity *= 9.0f;
		properties.emissionRate *= 2.5f;
		properties.maxParticles *= 8;

		SceneSetup::CreateObject({ area.left + area.width * 0.5f, area.top + area.height - FLOOR_INSET * 3.0f }, root)
			->AddComponent<ParticleEmitter>(properties);

		return {};
	}

	/** @brief A glow under the fire. */
	Color PaintWindow(int x, int y, int width, int height)
	{
		auto reach = std::hypot((x - width * 0.5f) / 320.0f, (y - (height - FLOOR_INSET * 2.0f)) / 220.0f);

		if (reach >= 1.0f)
			return WINDOW_COLOR;

		return ColorUtils::Mix(WINDOW_COLOR, Constants::Palette::ACCENT_COLOR, (1.0f - reach) * (1.0f - reach) * 0.35f);
	}
}


namespace ParticlesShowcase
{
	Showcase Create()
	{
		return Showcase
		{
			.name = "Particles",
			.description = "Five built-in presets: fire, smoke, sparks, explosion and dust.",
			.open = []() { SceneManager::LoadScene<ParticleShowcaseScene>(); },
			.preview = SpawnPreview,
			.paint = PaintWindow
		};
	}
}