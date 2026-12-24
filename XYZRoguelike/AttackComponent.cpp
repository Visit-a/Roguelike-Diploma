#include "AttackComponent.h"
#include "HealthComponent.h"
#include <GameWorld.h>
#include <Logger.h>
#include <RenderSystem.h>
#include <algorithm>
#include <stdexcept>

using namespace XYZEngine;

namespace XYZRoguelike
{
	AttackComponent::AttackComponent(GameObject *gameObject) : Component(gameObject)
	{
		health = gameObject->GetComponent<HealthComponent>();
		if (health == nullptr)
		{
			throw std::logic_error("AttackComponent requires HealthComponent");
		}
	}

	void AttackComponent::Configure(int newDamage, float newCooldown, bool newUseKeyboard)
	{
		if (newDamage <= 0 || newCooldown <= 0.f)
		{
			throw std::invalid_argument("Attack damage and cooldown must be positive");
		}

		damage = newDamage;
		cooldown = newCooldown;
		useKeyboard = newUseKeyboard;
		timeUntilAttack = 0.f;
		effectTime = 0.f;
		lastDamage = 0;
	}

	void AttackComponent::Update(float deltaTime)
	{
		if (useKeyboard)
		{
			if (regenDelay > 0.f)
				regenDelay -= deltaTime;
			else
				stamina = std::min(100.f, stamina + 25.f * deltaTime);
		}
		timeUntilAttack = std::max(0.f, timeUntilAttack - deltaTime);
		effectTime = std::max(0.f, effectTime - deltaTime);
		if (!useKeyboard ||
		    (RenderSystem::Instance()->GetMainWindow().hasFocus() && sf::Keyboard::isKeyPressed(sf::Keyboard::Space)))
			TryAttack();
	}

	void AttackComponent::TryAttack()
	{
		if (!health->IsAlive() || damage <= 0 || timeUntilAttack > 0.f)
		{
			return;
		}

		if (useKeyboard)
		{
			if (stamina < 20.f)
				return;
			stamina -= 20.f;
			regenDelay = 0.65f;
			timeUntilAttack = cooldown; // A missed swing also costs stamina.
		}

		auto world = GameWorld::Instance();
		const auto position = gameObject->GetComponent<TransformComponent>()->GetWorldPosition();
		// An accepted player swing shows an effect even when it misses.
		if (useKeyboard)
		{
			attackPosition = {position.x, position.y};
			effectTime = effectDuration;
			lastDamage = 0;
		}
		float closest = useKeyboard ? 68.f : 48.f;
		HealthComponent *target = nullptr;

		for (auto *object : world->GetGameObjects())
		{
			auto candidate = object->GetComponent<HealthComponent>();
			if (candidate == nullptr || !candidate->IsAlive() || candidate->GetTeam() == health->GetTeam())
			{
				continue;
			}

			const auto otherPosition = object->GetComponent<TransformComponent>()->GetWorldPosition();
			const float distance = (otherPosition - position).GetLength();
			if (distance <= closest)
			{
				closest = distance;
				target = candidate;
			}
		}

		if (target == nullptr)
		{
			return;
		}

		const int appliedDamage = target->TakeDamage(damage);
		timeUntilAttack = cooldown;
		auto targetObject = target->GetGameObject();
		// Keep only coordinates and the actual damage: the target can be destroyed this frame.
		const auto targetPosition = targetObject->GetComponent<TransformComponent>()->GetWorldPosition();
		attackPosition = {position.x, position.y};
		hitPosition = {targetPosition.x, targetPosition.y};
		lastDamage = appliedDamage;
		effectTime = effectDuration;
		auto logger = Logger::Instance();
		logger->Info(gameObject->GetName() + " attacks " + targetObject->GetName() +
		             ": damage=" + std::to_string(appliedDamage) + ", armor=" + std::to_string(target->GetArmor()) +
		             ", HP=" + std::to_string(target->GetHealth()));

		if (!target->IsAlive())
		{
			logger->Info(targetObject->GetName() + " defeated");
			if (target->GetTeam() == Team::Enemy)
			{
				world->DestroyGameObject(targetObject);
			}
		}
	}

	void AttackComponent::Render()
	{
		if (effectTime <= 0.f)
			return;

		float opacity = GetEffectOpacity();
		float range = useKeyboard ? 68.f : 48.f;
		float radius = 24.f + (range - 24.f) * (1.f - opacity);
		sf::Color color = useKeyboard ? sf::Color(110, 255, 222) : sf::Color(255, 110, 78);
		color.a = static_cast<sf::Uint8>(220.f * opacity);

		sf::CircleShape swing(radius, 48);
		swing.setOrigin(radius, radius);
		swing.setPosition(attackPosition);
		swing.setFillColor(sf::Color(color.r, color.g, color.b, static_cast<sf::Uint8>(34.f * opacity)));
		swing.setOutlineColor(color);
		swing.setOutlineThickness(4.f);
		RenderSystem::Instance()->Render(swing);

		if (lastDamage > 0)
		{
			sf::CircleShape impact(27.f + 8.f * (1.f - opacity), 32);
			impact.setOrigin(impact.getRadius(), impact.getRadius());
			impact.setPosition(hitPosition);
			sf::Color hitColor = useKeyboard ? sf::Color(255, 227, 120) : sf::Color(255, 91, 91);
			hitColor.a = static_cast<sf::Uint8>(220.f * opacity);
			impact.setOutlineColor(hitColor);
			impact.setOutlineThickness(3.f);
			impact.setFillColor(sf::Color(hitColor.r, hitColor.g, hitColor.b, static_cast<sf::Uint8>(68.f * opacity)));
			RenderSystem::Instance()->Render(impact);
		}
	}
}
