#pragma once

#include <random>
#include <vector>
#include <cmath>
#include <Vector.h>

namespace XYZRoguelike
{
	class MazeGenerator
	{
	  public:
		using Map = std::vector<std::vector<bool>>;

		static Map Generate(int width, int height, XYZEngine::Vector2Di start, std::mt19937 &random);
	};
}
