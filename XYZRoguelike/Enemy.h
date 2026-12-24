#pragma once

#include <GameWorld.h>
#include <string>

namespace XYZRoguelike
{
	class Enemy
	{
	  public:
		Enemy(const XYZEngine::Vector2Df &position, const std::string &name = "Enemy");
		virtual ~Enemy() = default;
		XYZEngine::GameObject *GetGameObject();

	  private:
		XYZEngine::GameObject *gameObject;
	};
}
