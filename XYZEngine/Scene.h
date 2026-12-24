#pragma once
#include <SFML/Window/Event.hpp>

namespace XYZEngine
{
	class Scene
	{
	  public:
		virtual ~Scene() = default;
		virtual void Start() = 0;
		virtual void Restart() = 0;
		virtual void Stop() = 0;
		virtual void HandleEvent(const sf::Event &)
		{
		}
		virtual bool IsPlaying() const
		{
			return true;
		}
		virtual void Update(float)
		{
		}
		virtual void DrawOverlay()
		{
		}
	};
}
