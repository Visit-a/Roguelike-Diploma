#include "pch.h"
#include "SpriteColliderComponent.h"
#include <stdexcept>

namespace XYZEngine
{
	SpriteColliderComponent::SpriteColliderComponent(GameObject *gameObject) : ColliderComponent(gameObject)
	{
		renderer = gameObject->GetComponent<SpriteRendererComponent>();
		if (!renderer)
			throw std::logic_error("SpriteCollider requires a renderer");
		Update(0.f);
		PhysicsSystem::Instance()->Subscribe(this);
	}
	SpriteColliderComponent::~SpriteColliderComponent()
	{
		PhysicsSystem::Instance()->Unsubscribe(this);
	}

	void SpriteColliderComponent::Update(float deltaTime)
	{
		renderer->SyncTransform();
		bounds = renderer->GetSprite()->getGlobalBounds();
	}
	void SpriteColliderComponent::Render()
	{
	}
}