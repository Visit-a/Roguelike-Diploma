#pragma once

#include <Component.h>
#include <SFML/System/Vector2.hpp>

namespace XYZRoguelike
{
	class HealthComponent;

	class AttackComponent : public XYZEngine::Component
	{
	  public:
		AttackComponent(XYZEngine::GameObject *gameObject);

		void Configure(int damage, float cooldown, bool useKeyboard);
		void Update(float deltaTime) override;
		void Render() override;
		void TryAttack();
		int GetDamage() const
		{
			return damage;
		}
		float GetCooldown() const
		{
			return cooldown;
		}
		float GetCooldownRemaining() const
		{
			return timeUntilAttack;
		}
		float GetEffectOpacity() const
		{
			return effectTime / effectDuration;
		}
		int GetLastDamage() const
		{
			return lastDamage;
		}
		sf::Vector2f GetHitPosition() const
		{
			return hitPosition;
		}
		int GetStamina() const
		{
			return static_cast<int>(stamina);
		}

	  private:
		HealthComponent *health;
		float stamina = 100.f;
		float regenDelay = 0.f;
		int damage = 0;
		float cooldown = 0.f;
		float timeUntilAttack = 0.f;
		bool useKeyboard = false;
		static constexpr float effectDuration = 0.30f;
		float effectTime = 0.f;
		int lastDamage = 0;
		sf::Vector2f attackPosition;
		sf::Vector2f hitPosition;
	};
}
