#include "Player.h"
#include "AttackComponent.h"
#include "HealthComponent.h"
#include <Logger.h>
#include <ResourceSystem.h>
#include <SpriteColliderComponent.h>
#include <MovementComponent.h>
#include <stdexcept>

using namespace XYZEngine;

namespace XYZRoguelike
{
	Player::Player(const Vector2Df &position)
	{
		auto texture = ResourceSystem::Instance()->GetTextureShared("ball");
		if (texture == nullptr)
		{
			throw std::logic_error("Player texture is not initialized");
		}

		gameObject = GameWorld::Instance()->CreateGameObject("Player");
		auto transform = gameObject->GetComponent<TransformComponent>();
		transform->SetWorldPosition(position);

		auto renderer = gameObject->AddComponent<SpriteRendererComponent>();
		renderer->SetTexture(*texture);
		renderer->SetPixelSize(32, 32);

		auto camera = gameObject->AddComponent<CameraComponent>();
		camera->SetWindow(&RenderSystem::Instance()->GetMainWindow());
		camera->SetBaseResolution(1280, 720);

		gameObject->AddComponent<InputComponent>();
		auto movement = gameObject->AddComponent<MovementComponent>();
		movement->SetSpeed(200.f);

		gameObject->AddComponent<RigidbodyComponent>();
		gameObject->AddComponent<SpriteColliderComponent>();

		auto health = gameObject->AddComponent<HealthComponent>();
		health->Configure(100, 3, Team::Player);
		gameObject->AddComponent<AttackComponent>()->Configure(35, 0.45f, true);

		Logger::Instance()->Info("Spawned Player: HP=" + std::to_string(health->GetHealth()) +
		                         ", armor=" + std::to_string(health->GetArmor()));
	}

	XYZEngine::GameObject *Player::GetGameObject()
	{
		return gameObject;
	}
}
