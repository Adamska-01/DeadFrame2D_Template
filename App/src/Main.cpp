#include "Application.h"
#include <Utilities/IO/FileSystem/PathMountResolver.h>


int main(int argc, char** argv)
{
	DF2D::Utilities::PathMountResolver::SetMountPrefix("Core");

	Application().Run();

	return 0;
}