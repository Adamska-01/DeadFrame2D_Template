#include "Application.h"
#include <Utilities/IO/FileSystem/PathMountResolver.h>
// SDL.h renames main() to SDL_main on some platforms. Windows builds need it to link with SDL2main.
#include <SDL.h>


int main(int argc, char** argv)
{
	DF2D::Utilities::PathMountResolver::SetMountPrefix("Core");

	Application().Run();

	return 0;
}