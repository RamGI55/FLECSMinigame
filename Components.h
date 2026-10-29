
#pragma once 
#include <cstdint>

namespace Components
{
	struct Position
	{
		int16_t x, y; 
	};

	struct Velocity
	{
		int16_t x, y; 
	};

	struct Health
	{
		int16_t h; 
	};

	struct Gravity
	{
		double g; 
	};

	struct BlockLayout
	{
		int16_t x, y; 
	};
}