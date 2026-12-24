#pragma once

#include <cstddef>
#include <memory>
#include <random>
#include <vector>
#include "Creeper.h"

namespace XYZRoguelike
{
	class CreeperSpawner
	{
	  public:
		CreeperSpawner(std::size_t count, CreeperType type);

		std::vector<std::unique_ptr<Creeper>> Spawn(std::vector<XYZEngine::Vector2Df> &positions,
		                                            std::mt19937 &random) const;

	  private:
		std::size_t count;
		CreeperType type;
	};
}
