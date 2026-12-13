#include "Application.h"
#include "Constants/Paths/AppPaths.h"
#include "Scenes/ExampleScene.h"
#include "Utilities/Settings/PlayerSettingsIO.h"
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
	// Engine config first, then this app's overrides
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

	// So saved settings apply at startup, not only once the Settings screen opens
	PlayerSettingsIO::Apply(coreCtx, PlayerSettingsIO::Load());

	SceneManager::LoadScene<ExampleScene>();
}