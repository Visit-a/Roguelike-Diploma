#include "FindPlayerComponent.h"
#include <GameWorld.h>
#include <algorithm>

using namespace XYZEngine;

namespace XYZRoguelike
{
	FindPlayerComponent::FindPlayerComponent(XYZEngine::GameObject *gameObject) : Component(gameObject)
	{
	}

	void FindPlayerComponent::Update(float deltaTime)
	{
		auto player = GameWorld::Instance()->FindByName("Player");
		if (player == nullptr)
		{
			return;
		}

		auto transform = gameObject->GetComponent<TransformComponent>();
		auto playerTransform = player->GetComponent<TransformComponent>();
		auto direction = playerTransform->GetWorldPosition() - transform->GetWorldPosition();
		float distance = direction.GetLength();
		if (distance > 0.f && distance <= radius)
		{
			float step = std::min(speed * deltaTime, distance);
			transform->MoveBy((step / distance) * direction);
		}
	}

	void FindPlayerComponent::Render()
	{
	}

	void FindPlayerComponent::SetRadius(float newRadius)
	{
		radius = newRadius;
	}

	void FindPlayerComponent::SetSpeed(float newSpeed)
	{
		speed = newSpeed;
	}
}
