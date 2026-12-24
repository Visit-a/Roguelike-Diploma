#include "pch.h"
#include "PhysicsSystem.h"
#include <cassert>

namespace XYZEngine
{
	PhysicsSystem *PhysicsSystem::Instance()
	{
		static PhysicsSystem physicsSystem;
		return &physicsSystem;
	}

	float PhysicsSystem::GetFixedDeltaTime() const
	{
		return fixedDeltaTime;
	}

	void PhysicsSystem::Update()
	{
		for (int i = 0; i < colliders.size(); i++)
		{
			auto body = colliders[i]->GetGameObject()->GetComponent<RigidbodyComponent>();
			if (body->GetKinematic())
			{
				continue;
			}

			// Resolve other actors first. A group of enemies must not push the player into a wall.
			for (int pass = 0; pass < 2; ++pass)
			{
				for (int j = 0; j < colliders.size(); j++)
				{
					bool solidWall = colliders[j]->GetGameObject()->GetComponent<RigidbodyComponent>()->GetKinematic();
					if (j == i || solidWall != (pass == 1))
					{
						continue;
					}

					sf::FloatRect intersection;
					if (colliders[i]->bounds.intersects(colliders[j]->bounds, intersection))
					{
						if (colliders[i]->isTrigger != colliders[j]->isTrigger)
						{
							if (triggersEnteredPair.find(colliders[i]) == triggersEnteredPair.end() &&
							    triggersEnteredPair.find(colliders[j]) == triggersEnteredPair.end())
							{
								auto trigger = new Trigger(colliders[i], colliders[j]);
								colliders[i]->OnTriggerEnter(*trigger);
								colliders[j]->OnTriggerEnter(*trigger);

								triggersEnteredPair.emplace(colliders[i], colliders[j]);
							}
						}
						else if (!colliders[i]->isTrigger)
						{
							auto &a = colliders[i]->bounds;
							const auto &b = colliders[j]->bounds;
							const auto left = b.left - (a.left + a.width);
							const auto right = b.left + b.width - a.left;
							const auto down = b.top - (a.top + a.height);
							const auto up = b.top + b.height - a.top;
							const float dx = std::abs(left) < std::abs(right) ? left : right;
							const float dy = std::abs(down) < std::abs(up) ? down : up;
							const auto offset = std::abs(dx) < std::abs(dy) ? Vector2Df{dx, 0} : Vector2Df{0, dy};
							colliders[i]->GetGameObject()->GetComponent<TransformComponent>()->MoveBy(offset);
							a.left += offset.x;
							a.top += offset.y;
							Collision hit(colliders[i], colliders[j], intersection);
							colliders[i]->OnCollision(hit);
							colliders[j]->OnCollision(hit);
						}
					}
				}
			}
		}

		for (auto triggeredPair = triggersEnteredPair.cbegin(), nextTriggeredPair = triggeredPair;
		     triggeredPair != triggersEnteredPair.cend(); triggeredPair = nextTriggeredPair)
		{
			++nextTriggeredPair;
			if (!triggeredPair->first->bounds.intersects(triggeredPair->second->bounds))
			{
				auto trigger = new Trigger(triggeredPair->first, triggeredPair->second);
				triggeredPair->first->OnTriggerExit(*trigger);
				triggeredPair->second->OnTriggerExit(*trigger);

				triggersEnteredPair.erase(triggeredPair);
			}
		}
	}

	void PhysicsSystem::Subscribe(ColliderComponent *collider)
	{
		assert(collider != nullptr);
		colliders.push_back(collider);
	}
	void PhysicsSystem::Unsubscribe(ColliderComponent *collider)
	{
		assert(collider != nullptr);

		colliders.erase(std::remove_if(colliders.begin(), colliders.end(),
		                               [collider](ColliderComponent *obj) { return obj == collider; }),
		                colliders.end());
	}
}