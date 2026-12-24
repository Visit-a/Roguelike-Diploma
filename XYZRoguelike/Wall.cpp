#include "Wall.h"
#include <Logger.h>
#include <SpriteRendererComponent.h>
#include <SpriteColliderComponent.h>
#include <stdexcept>

using namespace XYZEngine;

namespace XYZRoguelike
{
	Wall::Wall(const Vector2Df position, int textureMapIndex)
	{
		auto resources = ResourceSystem::Instance();
		auto texture = resources->GetTextureMapElementShared("level_walls", textureMapIndex);
		if (texture == nullptr)
		{
			texture = resources->GetTextureShared("wall_fallback");
		}
		if (texture == nullptr)
		{
			throw std::logic_error("Wall texture is not initialized");
		}

		gameObject = GameWorld::Instance()->CreateGameObject("Wall");
		gameObject->GetComponent<TransformComponent>()->SetWorldPosition(position);

		auto renderer = gameObject->AddComponent<SpriteRendererComponent>();
		renderer->SetTexture(*texture);
		renderer->SetPixelSize(128, 128);

		gameObject->AddComponent<RigidbodyComponent>()->SetKinematic(true);
		gameObject->AddComponent<SpriteColliderComponent>();

		Logger::Instance()->Info("Spawned Wall at (" + std::to_string(static_cast<int>(position.x)) + ", " +
		                         std::to_string(static_cast<int>(position.y)) + ")");
	}
}
