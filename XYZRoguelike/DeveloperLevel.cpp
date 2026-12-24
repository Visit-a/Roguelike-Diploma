#include "DeveloperLevel.h"

#include "CreeperSpawner.h"
#include "HealthComponent.h"
#include "AttackComponent.h"
#include <RenderSystem.h>
#include "MazeGenerator.h"
#include <Logger.h>
#include <cassert>
#include <cmath>
#include <random>
#include <string>

using namespace XYZEngine;

namespace XYZRoguelike
{
	void DeveloperLevel::Start()
	{
		ShowDifficulty();
	}

	void DeveloperLevel::BuildFloor()
	{
		Logger::Instance()->Info("Starting floor " + std::to_string(floorNumber));
		assert(player == nullptr && walls.empty() && normalCreepers.empty() && fastCreepers.empty());

		const int width = 8;
		const int height = 6;
		const float tileSize = 128.f;
		const Vector2Di start{3, 3};
		MazeGenerator::Map map;
		do
		{
			map = MazeGenerator::Generate(width, height, start, random);
		} while (map == previousMaze);
		previousMaze = map;

		std::vector<Vector2Df> spawnPositions;
		for (int y = 0; y <= height; ++y)
		{
			for (int x = 0; x <= width; ++x)
			{
				const Vector2Df position{x * tileSize, y * tileSize};
				if (!map[y][x])
				{
					if (x % 2 != 0 && y % 2 != 0 && Vector2Di{x, y} != start)
					{
						spawnPositions.push_back(position);
					}
					continue;
				}

				int textureIndex = 14;
				if (x == 0 && y == 0)
				{
					textureIndex = 25;
				}
				else if (x == width && y == 0)
				{
					textureIndex = 27;
				}
				else if (x == 0 && y == height)
				{
					textureIndex = 1;
				}
				else if (x == width && y == height)
				{
					textureIndex = 3;
				}
				else if (x == 0 || x == width)
				{
					textureIndex = 12;
				}
				else if (y == 0 || y == height)
				{
					textureIndex = 38;
				}

				walls.push_back(std::make_unique<Wall>(position, textureIndex));
			}
		}

		Logger::Instance()->Info("Maze ready");
		player = std::make_unique<Player>(Vector2Df{start.x * tileSize, start.y * tileSize});

		const CreeperSpawner normalSpawner(2, CreeperType::Normal);
		const CreeperSpawner fastSpawner(1, CreeperType::Fast);
		normalCreepers = normalSpawner.Spawn(spawnPositions, random);
		fastCreepers = fastSpawner.Spawn(spawnPositions, random);
		for (auto &enemy : normalCreepers)
			enemy->SetDifficulty(difficulty, random);
		for (auto &enemy : fastCreepers)
			enemy->SetDifficulty(difficulty, random);
		Logger::Instance()->Info("Creepers placed: normal=" + std::to_string(normalCreepers.size()) +
		                         ", fast=" + std::to_string(fastCreepers.size()));

		music = std::make_unique<Music>("music");
		screen = UiScreen::Game;
		nextFloorTime = 0.f;
		potions = 1;
		initialEnemies = EnemiesAlive();
		lastEnemies = initialEnemies;
		lastHealth = player->GetGameObject()->GetComponent<HealthComponent>()->GetHealth();
		selectedPauseAction = 0;
		Notify(L"Пробел — удар. Ранен? Открой рюкзак (I) и нажми H.");
		Logger::Instance()->Info("DeveloperLevel ready");
	}

	void DeveloperLevel::Update(float deltaTime)
	{
		if (screen == UiScreen::Victory)
		{
			nextFloorTime -= deltaTime;
			if (nextFloorTime <= 0.f)
				NextFloor();
			return;
		}
		if (screen != UiScreen::Game)
			return;
		assert(player != nullptr);
		auto health = player->GetGameObject()->GetComponent<HealthComponent>();
		assert(health != nullptr);
		noticeTime = std::max(0.f, noticeTime - deltaTime);
		const int hp = health->GetHealth();
		const int enemies = EnemiesAlive();
		if (hp < lastHealth)
			Notify(sf::String(L"Получен урон: −") + std::to_string(lastHealth - hp) + L" HP");
		if (enemies < lastEnemies)
		{
			shards += lastEnemies - enemies;
			Notify(L"Крипер повержен. Получен осколок!");
		}
		lastHealth = hp;
		lastEnemies = enemies;
		if (!health->IsAlive())
		{
			screen = UiScreen::Defeat;
			Logger::Instance()->Info("Defeat screen");
		}
		else if (enemies == 0)
		{
			screen = UiScreen::Victory;
			nextFloorTime = 3.f;
			Logger::Instance()->Info("Victory screen");
		}
	}

	void DeveloperLevel::Notify(const sf::String &message)
	{
		notice = message;
		noticeTime = 2.4f;
	}

	void DeveloperLevel::LoadInterface()
	{
		ui.Load();
	}

	int DeveloperLevel::EnemiesAlive() const
	{
		int count = 0;
		for (auto *object : GameWorld::Instance()->GetGameObjects())
		{
			auto health = object->GetComponent<HealthComponent>();
			if (health && health->GetTeam() == Team::Enemy && health->IsAlive())
				++count;
		}
		return count;
	}

	void DeveloperLevel::DrawOverlay()
	{
		auto &window = RenderSystem::Instance()->GetMainWindow();
		auto worldView = window.getView();
		window.setView(sf::View({0, 0, 1280, 720}));
		if (screen == UiScreen::DifficultyMenu)
		{
			ui.DrawDifficulty(window, selectedDifficulty);
			window.setView(worldView);
			return;
		}

		// Damage numbers stay upright in the screen view, above the world-space effects.
		const auto windowSize = window.getSize();
		if (windowSize.x > 0 && windowSize.y > 0)
		{
			for (auto *object : GameWorld::Instance()->GetGameObjects())
			{
				auto attack = object->GetComponent<AttackComponent>();
				if (!attack || attack->GetLastDamage() <= 0 || attack->GetEffectOpacity() <= 0.f)
					continue;
				const auto pixel = window.mapCoordsToPixel(attack->GetHitPosition(), worldView);
				bool isPlayer = object->GetComponent<HealthComponent>()->GetTeam() == Team::Player;
				ui.DrawDamage(window, 1280.f * static_cast<float>(pixel.x) / static_cast<float>(windowSize.x),
				              720.f * static_cast<float>(pixel.y) / static_cast<float>(windowSize.y),
				              attack->GetLastDamage(), isPlayer, attack->GetEffectOpacity());
			}
		}

		// Every living creeper in random mode gets a number and a matching visible buff.
		std::vector<sf::String> buffs;
		if (difficulty == Difficulty::Unpredictable)
		{
			int number = 0;
			const auto &objects = GameWorld::Instance()->GetGameObjects();
			for (const auto *group : {&normalCreepers, &fastCreepers})
			{
				for (const auto &enemy : *group)
				{
					++number;
					const auto *object = enemy->GetGameObject();
					// A defeated enemy stays in the spawn list but its GameObject was removed.
					if (std::find(objects.begin(), objects.end(), object) == objects.end() ||
					    !object->GetComponent<HealthComponent>()->IsAlive())
						continue;
					buffs.push_back(sf::String(std::to_string(number) + ": ") + ui.BuffName(enemy->GetBuff()));
					const auto pos = object->GetComponent<TransformComponent>()->GetWorldPosition();
					const auto pixel = window.mapCoordsToPixel(sf::Vector2f(pos.x, pos.y), worldView);
					const auto size = window.getSize();
					if (size.x > 0 && size.y > 0)
					{
						ui.DrawEnemyNumber(window, 1280.f * static_cast<float>(pixel.x) / static_cast<float>(size.x),
						                   720.f * static_cast<float>(pixel.y) / static_cast<float>(size.y), number);
					}
				}
			}
		}

		auto *hero = player->GetGameObject();
		auto attack = hero->GetComponent<AttackComponent>();
		ui.DrawHud(window, hero->GetComponent<HealthComponent>()->GetHealth(), attack->GetStamina(), EnemiesAlive(),
		           floorNumber, difficulty, buffs, attack->GetCooldownRemaining(), attack->GetCooldown());
		if (screen == UiScreen::Inventory)
			ui.DrawInventory(window, potions, shards);
		else if (screen == UiScreen::Pause)
			ui.DrawPause(window, selectedPauseAction);
		else if (screen == UiScreen::Victory || screen == UiScreen::Defeat)
			ui.DrawResult(window, screen == UiScreen::Victory, initialEnemies - EnemiesAlive(), initialEnemies,
			              floorNumber, shards, static_cast<int>(std::ceil(nextFloorTime)));
		else if (noticeTime > 0.f)
			ui.DrawNotice(window, notice, noticeTime);
		window.setView(worldView);
	}

	void DeveloperLevel::HandleEvent(const sf::Event &event)
	{
		if (event.type != sf::Event::KeyPressed)
			return;
		const auto key = event.key.code;
		if (screen == UiScreen::DifficultyMenu)
		{
			if (key == sf::Keyboard::Down)
				selectedDifficulty = (selectedDifficulty + 1) % 4;
			else if (key == sf::Keyboard::Up)
				selectedDifficulty = (selectedDifficulty + 3) % 4;
			else if (key == sf::Keyboard::Enter)
			{
				difficulty = static_cast<Difficulty>(selectedDifficulty);
				Restart();
			}
			else if (key == sf::Keyboard::Escape)
				RenderSystem::Instance()->GetMainWindow().close();
			return;
		}
		if (screen == UiScreen::Victory)
		{
			if (key == sf::Keyboard::Enter)
				NextFloor();
			else if (key == sf::Keyboard::Escape)
				ShowDifficulty();
			return;
		}
		if (screen == UiScreen::Defeat)
		{
			if (key == sf::Keyboard::R || key == sf::Keyboard::Enter)
				Restart();
			else if (key == sf::Keyboard::Escape)
				ShowDifficulty();
			return;
		}
		if (screen == UiScreen::Pause)
		{
			if (key == sf::Keyboard::Escape)
				screen = UiScreen::Game;
			else if (key == sf::Keyboard::Down)
				selectedPauseAction = (selectedPauseAction + 1) % 4;
			else if (key == sf::Keyboard::Up)
				selectedPauseAction = (selectedPauseAction + 3) % 4;
			else if (key == sf::Keyboard::Enter)
			{
				if (selectedPauseAction == 0)
					screen = UiScreen::Game;
				else if (selectedPauseAction == 1)
					Restart();
				else if (selectedPauseAction == 2)
					ShowDifficulty();
				else
					RenderSystem::Instance()->GetMainWindow().close();
			}
			return;
		}
		if (key == sf::Keyboard::Space && screen == UiScreen::Game)
		{
			player->GetGameObject()->GetComponent<AttackComponent>()->TryAttack();
			return;
		}
		if (key == sf::Keyboard::Escape && screen == UiScreen::Game)
		{
			selectedPauseAction = 0;
			screen = UiScreen::Pause;
			Logger::Instance()->Info("Pause opened");
			return;
		}
		if ((key == sf::Keyboard::I || key == sf::Keyboard::Tab) && screen == UiScreen::Game)
		{
			screen = UiScreen::Inventory;
			Logger::Instance()->Info("Inventory opened");
		}
		else if ((key == sf::Keyboard::I || key == sf::Keyboard::Tab || key == sf::Keyboard::Escape) &&
		         screen == UiScreen::Inventory)
		{
			screen = UiScreen::Game;
		}
		else if (key == sf::Keyboard::H && potions > 0 && screen == UiScreen::Inventory)
		{
			auto health = player->GetGameObject()->GetComponent<HealthComponent>();
			if (health->GetHealth() < 100)
			{
				health->Heal(35);
				--potions;
				lastHealth = health->GetHealth();
				Notify(L"Зелье восстановило здоровье.");
				Logger::Instance()->Info("Healing potion used");
			}
		}
	}

	void DeveloperLevel::Restart()
	{
		Stop();
		floorNumber = 1;
		shards = 0;
		BuildFloor();
	}

	void DeveloperLevel::NextFloor()
	{
		Stop();
		++floorNumber;
		BuildFloor();
	}

	void DeveloperLevel::ShowDifficulty()
	{
		Stop();
		selectedDifficulty = static_cast<int>(difficulty);
		screen = UiScreen::DifficultyMenu;
	}

	void DeveloperLevel::Stop()
	{
		music.reset();
		walls.clear();
		normalCreepers.clear();
		fastCreepers.clear();
		player.reset();
		GameWorld::Instance()->Clear();
		screen = UiScreen::DifficultyMenu;
		Logger::Instance()->Info("DeveloperLevel stopped");
	}
}
