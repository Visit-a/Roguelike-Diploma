#pragma once

#include <Component.h>

namespace XYZRoguelike
{
	class FindPlayerComponent : public XYZEngine::Component
	{
	  public:
		FindPlayerComponent(XYZEngine::GameObject *gameObject);

		void Update(float deltaTime) override;
		void Render() override;
		void SetRadius(float newRadius);
		void SetSpeed(float newSpeed);
		float GetSpeed() const
		{
			return speed;
		}

	  private:
		float radius = 0.f;
		float speed = 0.f;
	};
}
