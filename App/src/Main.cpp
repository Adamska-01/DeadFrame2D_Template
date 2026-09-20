#include "Application.h"
#include <Utilities/IO/FileSystem/PathMountResolver.h>
// SDL.h includes SDL_main.h, which maps main() to SDL_main on platforms that use a different
// entry point. This is required for the Windows windowed build to link correctly with SDL2main.
#include <SDL.h>


int main(int argc, char** argv)
{
	DF2D::Utilities::PathMountResolver::SetMountPrefix("Core");

	Application().Run();

	return 0;
}