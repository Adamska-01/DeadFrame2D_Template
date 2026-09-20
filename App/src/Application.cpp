#include "Application.h"
#include "Data/PlayerSettingsIO.h"
#include "Scenes/ExampleScene.h"
#include <Core/Context/SystemInitializer.h>
#include <Core/Context/Systems/Window/Window.h>


using namespace DF2D::Core;
using namespace DF2D::Engine;


Application::Application()
{
	auto coreCtx = systemInitializer->GetCoreContext();
	coreCtx.window->SetWindowTitle("DeadFrame2D Template");

	// Applied here, not just when the Settings scene opens, so a saved fullscreen/volume/resolution
	// choice takes effect the moment the game boots.
	PlayerSettingsIO::Apply(coreCtx, PlayerSettingsIO::Load());

	SceneManager::LoadScene<ExampleScene>();
}