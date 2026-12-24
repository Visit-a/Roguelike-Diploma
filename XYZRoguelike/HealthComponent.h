#pragma once

#include <Component.h>

namespace XYZRoguelike
{
	enum class Team
	{
		Player,
		Enemy
	};

	class HealthComponent : public XYZEngine::Component
	{
	  public:
		HealthComponent(XYZEngine::GameObject *gameObject);

		void Configure(int health, int armor, Team team);
		int TakeDamage(int damage);
		void Heal(int amount);
		int GetHealth() const;
		int GetArmor() const;
		Team GetTeam() const;
		bool IsAlive() const;

		void Update(float deltaTime) override;
		void Render() override;

	  private:
		int health = 0;
		int maxHealth = 0;
		int armor = 0;
		Team team = Team::Enemy;
	};
}
