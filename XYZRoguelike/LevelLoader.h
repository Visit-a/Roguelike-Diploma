#pragma once

#include "Block.h"
#include "ThreeHitBlock.h"

#include <vector>
#include <cstddef>
#include <string>
#include <memory>
#include <map>

namespace XYZRoguelike
{
	enum class BlockType
	{
		Simple,
		ThreeHit,
		Unbreackable
	};

	struct Level
	{
		std::vector<std::pair<sf::Vector2i, BlockType>> m_blocks;
	};

	class LevelLoader final
	{
	  public:
		LevelLoader()
		{
			LoadLevelsFromFile();
		};
		Level &GetLevel(std::size_t i);
		~LevelLoader() = default;
		std::size_t GetLevelCount();

	  private:
		void LoadLevelsFromFile();

		static BlockType CharToBlockType(char symbol);
		std::vector<Level> levels;
	};

}
