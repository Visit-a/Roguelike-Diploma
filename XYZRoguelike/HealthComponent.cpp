#include "HealthComponent.h"
#include <algorithm>
#include <cassert>
#include <stdexcept>

namespace XYZRoguelike
{
	HealthComponent::HealthComponent(XYZEngine::GameObject *gameObject) : Component(gameObject)
	{
	}

	void HealthComponent::Configure(int newHealth, int newArmor, Team newTeam)
	{
		if (newHealth <= 0 || newArmor < 0)
		{
			throw std::invalid_argument("Health must be positive and armor must be nonnegative");
		}

		health = newHealth;
		maxHealth = newHealth;
		armor = newArmor;
		team = newTeam;
	}

	int HealthComponent::TakeDamage(int damage)
	{
		if (!IsAlive() || damage <= 0)
		{
			return 0;
		}

		const int appliedDamage = std::min(health, std::max(1, damage - armor));
		health -= appliedDamage;
		assert(health >= 0);
		return appliedDamage;
	}

	void HealthComponent::Heal(int amount)
	{
		if (IsAlive() && amount > 0)
			health = std::min(maxHealth, health + amount);
	}

	int HealthComponent::GetHealth() const
	{
		return health;
	}

	int HealthComponent::GetArmor() const
	{
		return armor;
	}

	Team HealthComponent::GetTeam() const
	{
		return team;
	}

	bool HealthComponent::IsAlive() const
	{
		return health > 0;
	}

	void HealthComponent::Update(float deltaTime)
	{
	}

	void HealthComponent::Render()
	{
	}
}
