#pragma once
#include "Constants/UI/ParticlesLayout.h"
#include <array>
#include <Data/Components/Particles/ParticleEmitterProperties.h>
#include <string>
#include <utility>


namespace ParticlePresetCatalog
{
	/** @brief The built-in presets, scaled up to fill a lane. Listed left to right. */
	std::array<std::pair<std::string, DF2D::Data::ParticleEmitterProperties>, Constants::ParticlesLayout::PRESET_COUNT> CreateStagePresets();
}