#include "Utilities/Text/TextFormat.h"
#include <cstdio>


namespace TextFormat
{
	std::string Decimal(float value, int places)
	{
		char buffer[32];

		std::snprintf(buffer, sizeof(buffer), "%.*f", places, value);

		return buffer;
	}
}