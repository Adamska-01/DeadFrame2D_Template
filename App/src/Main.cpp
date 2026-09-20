#include "Application.h"
#include <Utilities/IO/FileSystem/PathMountResolver.h>
// SDL_main.h (pulled in by SDL.h) #defines main to SDL_main on platforms that need a different real
// entry point -- WinMain on Windows -- so SDL2main.lib has something of ours to call. Without this
// include the rename never happens: this stays a plain "main" that a WindowedApp build's WinMain
// requirement can't satisfy, which is exactly why Release failed to link.
#include <SDL.h>


int main(int argc, char** argv)
{
	DF2D::Utilities::PathMountResolver::SetMountPrefix("Core");

	Application().Run();

	return 0;
}