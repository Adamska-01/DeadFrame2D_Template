#include "Application.h"
#include "Scenes/ExampleScene.h"
#include <Core/Context/SystemInitializer.h>
#include <Core/Context/Systems/Window/Window.h>


using namespace DF2D::Core;
using namespace DF2D::Engine;


Application::Application()
{
	systemInitializer->GetCoreContext().window->SetWindowTitle("Hello World!");

	SceneManager::LoadScene<ExampleScene>();
}