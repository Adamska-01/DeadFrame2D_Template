#pragma once
#include <string>


namespace TextFormat
{
	/** @brief Formats a value with a fixed number of decimals. */
	std::string Decimal(float value, int places);
}