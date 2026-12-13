#include "Application.h"
#include "Constants/Paths/AppPaths.h"
#include "Data/PlayerSettingsIO.h"
#include "Scenes/ExampleScene.h"
#include <Core/Context/SystemInitializer.h>
#include <Core/Context/Systems/Window/Window.h>
#include <Models/Input/ActionMap/InputActionMapBucket.h>
#include <Utilities/IO/Serialization/JsonSerializer.h>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Models;
using namespace DF2D::Utilities;


namespace
{
	// The engine's own configuration, with this application's changes layered on top
	SystemConfig MakeConfig()
	{
		auto config = SystemConfig::LoadEngineDefaults();

		config.inputActionMaps.Merge(JsonSerializer::DeserializeFromFile<InputActionMapBucket>(Constants::Paths::Files::PLAYGROUND_CONTROLS));

		return config;
	}
}


Application::Application()
	: DeadFrameRuntime(MakeConfig())
{
	auto coreCtx = systemInitializer->GetCoreContext();
	coreCtx.window->SetWindowTitle("DeadFrame2D Template");

	// Applied here, not just when the Settings scene opens, so a saved fullscreen/volume/resolution
	// choice takes effect the moment the game boots.
	PlayerSettingsIO::Apply(coreCtx, PlayerSettingsIO::Load());

	SceneManager::LoadScene<ExampleScene>();
}