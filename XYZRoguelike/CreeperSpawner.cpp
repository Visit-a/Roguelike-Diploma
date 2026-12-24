#include "CreeperSpawner.h"

#include <algorithm>

namespace XYZRoguelike
{
	CreeperSpawner::CreeperSpawner(std::size_t count, CreeperType type) : count(count), type(type)
	{
	}

	std::vector<std::unique_ptr<Creeper>> CreeperSpawner::Spawn(std::vector<XYZEngine::Vector2Df> &positions,
	                                                            std::mt19937 &random) const
	{
		const auto amount = std::min(count, positions.size());
		std::vector<std::unique_ptr<Creeper>> creepers;
		creepers.reserve(amount);

		std::shuffle(positions.begin(), positions.end(), random);
		for (std::size_t i = 0; i < amount; ++i)
		{
			creepers.push_back(std::make_unique<Creeper>(positions.back(), type));
			positions.pop_back();
		}
		return creepers;
	}
}
