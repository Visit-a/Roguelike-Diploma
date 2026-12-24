#pragma once

#include "Component.h"

namespace XYZEngine
{
	class MovementComponent : public Component
	{
	  public:
		MovementComponent(GameObject *gameObject);

		void Update(float deltaTime) override;
		void Render() override;
		void SetSpeed(float newSpeed);

	  private:
		float speed = 0.f;
	};
}
