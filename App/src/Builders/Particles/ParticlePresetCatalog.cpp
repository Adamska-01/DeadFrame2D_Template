#include "Builders/Particles/ParticlePresetCatalog.h"
#include "Constants/Paths/AppPaths.h"
#include <cmath>
#include <Data/Components/Particles/ParticlePresets.h>


using namespace DF2D::Data;


namespace
{
	/**
	 * @param sizeScale: Size of each particle.
	 * @param spreadScale: Size of the whole effect.
	 */
	ParticleEmitterProperties ScaledUp(ParticleEmitterProperties properties, float sizeScale, float spreadScale)
	{
		properties.startSizeMin *= sizeScale;
		properties.startSizeMax *= sizeScale;
		properties.shapeSize *= spreadScale;
		properties.startSpeedMin *= spreadScale;
		properties.startSpeedMax *= spreadScale;
		properties.gravity *= spreadScale;

		// A larger area needs more particles to look as dense
		properties.maxParticles = static_cast<int>(properties.maxParticles * spreadScale);
		properties.emissionRate *= spreadScale;

		// Burst particles overlap, so scaling the count fully gives a white blob
		properties.burstCount = static_cast<int>(properties.burstCount * std::sqrt(spreadScale));

		return properties;
	}
}


namespace ParticlePresetCatalog
{
	std::array<std::pair<std::string, ParticleEmitterProperties>, Constants::ParticlesLayout::PRESET_COUNT> CreateStagePresets()
	{
		constexpr auto TEXTURE = Constants::Paths::Files::PARTICLE_DOT;

		// Sparks and Explosion are fast, so spread them less or they cross into other lanes
		return
		{
			{
				{ "Fire", ScaledUp(ParticlePresets::Fire(TEXTURE), 10.0f, 13.0f) },
				{ "Smoke", ScaledUp(ParticlePresets::Smoke(TEXTURE), 10.0f, 10.0f) },
				{ "Sparks", ScaledUp(ParticlePresets::Sparks(TEXTURE), 10.0f, 2.0f) },
				{ "Explosion", ScaledUp(ParticlePresets::Explosion(TEXTURE), 10.0f, 2.0f) },
				{ "Dust", ScaledUp(ParticlePresets::Dust(TEXTURE), 10.0f, 10.0f) }
			}
		};
	}
}