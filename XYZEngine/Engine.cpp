#include "pch.h"
#include "Engine.h"
#include <iostream>
#include "GameWorld.h"
#include "RenderSystem.h"
#include "Logger.h"
#include <cassert>

namespace XYZEngine
{
	Engine *Engine::Instance()
	{
		static Engine instance;
		return &instance;
	}

	Engine::Engine()
	{
		unsigned int seed = (unsigned int)time(nullptr);
		srand(seed);
	}

	void Engine::Run(Scene &scene)
	{
		Logger::Instance()->Info("Engine loop started");
		sf::Clock gameClock;
		sf::Event event;
		const float tick = PhysicsSystem::Instance()->GetFixedDeltaTime();
		assert(tick > 0.f);
		float accumulator = 0;

		while (RenderSystem::Instance()->GetMainWindow().isOpen())
		{
			sf::Time dt = gameClock.restart();
			float deltaTime = dt.asSeconds();

			while (RenderSystem::Instance()->GetMainWindow().pollEvent(event))
			{
				if (event.type == sf::Event::Closed)
				{
					RenderSystem::Instance()->GetMainWindow().close();
				}
				else
				{
					scene.HandleEvent(event);
				}
			}

			if (!RenderSystem::Instance()->GetMainWindow().isOpen())
			{
				break;
			}

			RenderSystem::Instance()->GetMainWindow().clear(sf::Color(19, 28, 31));

			accumulator += std::min(deltaTime, 0.1f);
			while (accumulator >= tick)
			{
				if (scene.IsPlaying())
				{
					GameWorld::Instance()->Update(tick);
					PhysicsSystem::Instance()->Update();
					GameWorld::Instance()->LateUpdate();
				}
				scene.Update(tick);
				accumulator -= tick;
			}
			GameWorld::Instance()->Render();
			scene.DrawOverlay();

			RenderSystem::Instance()->GetMainWindow().display();
		}
		Logger::Instance()->Info("Engine loop stopped");
	}
}