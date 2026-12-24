#pragma once

#include "Enemy.h"
#include <random>

namespace XYZRoguelike
{
	enum class Difficulty
	{
		Easy,
		Normal,
		Hard,
		Unpredictable
	};

	enum class EnemyBuff
	{
		None,
		Health,
		Damage,
		Speed
	};

	enum class CreeperType
	{
		Normal,
		Fast
	};

	class Creeper : public Enemy
	{
	  public:
		Creeper(const XYZEngine::Vector2Df &position, CreeperType type);
		void SetDifficulty(Difficulty difficulty, std::mt19937 &random);
		EnemyBuff GetBuff() const
		{
			return buff;
		}

	  private:
		CreeperType type;
		EnemyBuff buff = EnemyBuff::None;
	};
}
