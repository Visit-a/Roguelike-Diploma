#include "Creeper.h"

#include "FindPlayerComponent.h"
#include "HealthComponent.h"
#include "AttackComponent.h"
#include <Logger.h>
#include <SpriteRendererComponent.h>

namespace XYZRoguelike
{
	Creeper::Creeper(const XYZEngine::Vector2Df &position, CreeperType type)
	    : Enemy(position, type == CreeperType::Fast ? "FastCreeper" : "Creeper"), type(type)
	{
		if (type == CreeperType::Fast)
		{
			auto object = GetGameObject();
			object->GetComponent<FindPlayerComponent>()->SetSpeed(150.f);
			object->GetComponent<XYZEngine::SpriteRendererComponent>()->SetPixelSize(36, 36);
		}
	}
	void Creeper::SetDifficulty(Difficulty difficulty, std::mt19937 &random)
	{
		int hp = 65;
		int damage = 9;
		float speed = type == CreeperType::Fast ? 150.f : 100.f;
		float cooldown = 1.1f;
		buff = EnemyBuff::None;

		if (difficulty == Difficulty::Easy)
		{
			hp = 40;
			damage = 6;
			speed *= 0.8f;
			cooldown = 1.3f;
		}
		else if (difficulty == Difficulty::Hard)
		{
			hp = 85;
			damage = 12;
			speed *= 1.15f;
			cooldown = 0.95f;
		}
		else if (difficulty == Difficulty::Unpredictable)
		{
			buff = static_cast<EnemyBuff>(std::uniform_int_distribution<int>(1, 3)(random));
			if (buff == EnemyBuff::Health)
				hp += 25;
			else if (buff == EnemyBuff::Damage)
				damage += 4;
			else if (buff == EnemyBuff::Speed)
				speed += 30.f;
		}

		auto object = GetGameObject();
		object->GetComponent<HealthComponent>()->Configure(hp, 5, Team::Enemy);
		object->GetComponent<AttackComponent>()->Configure(damage, cooldown, false);
		object->GetComponent<FindPlayerComponent>()->SetSpeed(speed);
		XYZEngine::Logger::Instance()->Info(object->GetName() + " HP=" + std::to_string(hp) +
		                                    ", damage=" + std::to_string(damage) + ", speed=" + std::to_string(speed) +
		                                    ", buff=" + std::to_string(static_cast<int>(buff)));
	}
}
