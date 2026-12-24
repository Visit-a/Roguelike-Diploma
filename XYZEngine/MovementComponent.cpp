#include "pch.h"
#include "MovementComponent.h"
#include "GameObject.h"
#include "InputComponent.h"

namespace XYZEngine
{
	MovementComponent::MovementComponent(GameObject *gameObject) : Component(gameObject)
	{
	}

	void MovementComponent::Update(float deltaTime)
	{
		auto input = gameObject->GetComponent<InputComponent>();
		auto transform = gameObject->GetComponent<TransformComponent>();
		Vector2Df direction{input->GetHorizontalAxis(), input->GetVerticalAxis()};
		transform->MoveBy(speed * deltaTime * direction);
	}

	void MovementComponent::Render()
	{
	}

	void MovementComponent::SetSpeed(float newSpeed)
	{
		speed = newSpeed;
	}
}
