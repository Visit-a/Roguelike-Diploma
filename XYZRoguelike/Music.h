#pragma once

#include <GameWorld.h>
#include <string>

namespace XYZRoguelike
{
	class Music
	{
	  public:
		Music(const std::string &soundName);

	  private:
		XYZEngine::GameObject *gameObject = nullptr;
	};
}
