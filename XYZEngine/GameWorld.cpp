#include "pch.h"
#include "GameWorld.h"

namespace XYZEngine
{
	GameWorld *GameWorld::Instance()
	{
		static GameWorld world;
		return &world;
	}

	void GameWorld::Update(float deltaTime)
	{
		for (int i = 0; i < gameObjects.size(); i++)
		{
			gameObjects[i]->Update(deltaTime);
		}
	}
	void GameWorld::FixedUpdate(float deltaTime)
	{
		fixedCounter += deltaTime;
		if (fixedCounter > PhysicsSystem::Instance()->GetFixedDeltaTime())
		{
			fixedCounter -= PhysicsSystem::Instance()->GetFixedDeltaTime();
			PhysicsSystem::Instance()->Update();
		}
	}
	void GameWorld::Render()
	{
		for (int i = 0; i < gameObjects.size(); i++)
		{
			gameObjects[i]->Render();
		}
	}
	void GameWorld::LateUpdate()
	{
		while (!markedToDestroyGameObjects.empty())
		{
			DestroyGameObjectImmediate(markedToDestroyGameObjects.back());
		}
	}

	GameObject *GameWorld::CreateGameObject()
	{
		GameObject *newGameObject = new GameObject();
		gameObjects.push_back(newGameObject);
		return newGameObject;
	}
	GameObject *GameWorld::CreateGameObject(std::string name)
	{
		GameObject *newGameObject = new GameObject(name);
		gameObjects.push_back(newGameObject);
		return newGameObject;
	}
	GameObject *GameWorld::FindByName(const std::string &name) const
	{
		for (auto *object : gameObjects)
			if (object->GetName() == name)
				return object;
		return nullptr;
	}
	const std::vector<GameObject *> &GameWorld::GetGameObjects() const
	{
		return gameObjects;
	}

	void GameWorld::DestroyGameObject(GameObject *gameObject)
	{
		markedToDestroyGameObjects.push_back(gameObject);
	}
	void GameWorld::Clear()
	{
		while (!gameObjects.empty())
		{
			DestroyGameObjectImmediate(gameObjects.back());
		}

		fixedCounter = 0.f;
	}

	void GameWorld::Print() const
	{
		for (auto &obj : gameObjects)
		{
			if (obj == nullptr)
			{
				continue;
			}
			if (obj->GetComponent<TransformComponent>()->GetParent() == nullptr)
			{
				obj->Print();
			}
		}
	}

	void GameWorld::DestroyGameObjectImmediate(GameObject *gameObject)
	{
		auto parent = gameObject->GetComponent<TransformComponent>()->GetParent();
		if (parent != nullptr)
		{
			parent->GetGameObject()->RemoveChild(gameObject);
		}

		for (auto transform : gameObject->GetComponentsInChildren<TransformComponent>())
		{
			GameObject *gameObjectToDelete = transform->GetGameObject();

			gameObjects.erase(std::remove_if(gameObjects.begin(), gameObjects.end(),
			                                 [gameObjectToDelete](GameObject *obj)
			                                 { return obj == gameObjectToDelete; }),
			                  gameObjects.end());
			markedToDestroyGameObjects.erase(
			    std::remove_if(markedToDestroyGameObjects.begin(), markedToDestroyGameObjects.end(),
			                   [gameObjectToDelete](GameObject *obj) { return obj == gameObjectToDelete; }),
			    markedToDestroyGameObjects.end());

			delete gameObjectToDelete;
		}
	}
}