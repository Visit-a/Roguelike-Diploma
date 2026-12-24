#include "Enemy.h"
#include "FindPlayerComponent.h"
#include "AttackComponent.h"
#include "HealthComponent.h"
#include <Logger.h>
#include <ResourceSystem.h>
#include <SpriteColliderComponent.h>
#include <stdexcept>

using namespace XYZEngine;

namespace XYZRoguelike
{
	Enemy::Enemy(const Vector2Df &position, const std::string &name)
	{
		auto texture = ResourceSystem::Instance()->GetTextureShared("enemy");
		if (texture == nullptr)
		{
			throw std::logic_error("Enemy texture is not initialized");
		}

		gameObject = GameWorld::Instance()->CreateGameObject(name);
		auto transform = gameObject->GetComponent<TransformComponent>();
		transform->SetWorldPosition(position);

		auto renderer = gameObject->AddComponent<SpriteRendererComponent>();
		renderer->SetTexture(*texture);
		renderer->SetPixelSize(48, 48);

		auto search = gameObject->AddComponent<FindPlayerComponent>();
		search->SetRadius(260.f);
		search->SetSpeed(100.f);

		gameObject->AddComponent<RigidbodyComponent>();
		gameObject->AddComponent<SpriteColliderComponent>();

		auto health = gameObject->AddComponent<HealthComponent>();
		health->Configure(65, 5, Team::Enemy);
		gameObject->AddComponent<AttackComponent>()->Configure(9, 1.1f, false);

		Logger::Instance()->Info("Spawned " + name + ": HP=" + std::to_string(health->GetHealth()) +
		                         ", armor=" + std::to_string(health->GetArmor()));
	}

	XYZEngine::GameObject *Enemy::GetGameObject()
	{
		return gameObject;
	}
}
