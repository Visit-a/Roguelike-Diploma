#pragma once

#include "Scene.h"
#include "GameInterface.h"
#include "Player.h"
#include "Creeper.h"
#include "Wall.h"
#include "Music.h"
#include "MazeGenerator.h"
#include <memory>
#include <vector>

namespace XYZRoguelike
{
	enum class UiScreen
	{
		DifficultyMenu,
		Game,
		Inventory,
		Pause,
		Victory,
		Defeat
	};

	class DeveloperLevel : public XYZEngine::Scene
	{
	  public:
		void Start() override;
		void Restart() override;
		void Stop() override;
		void LoadInterface();
		void Update(float deltaTime) override;
		void DrawOverlay() override;
		void HandleEvent(const sf::Event &event) override;
		bool IsPlaying() const override
		{
			return screen == UiScreen::Game;
		}

		int GetFloorNumber() const
		{
			return floorNumber;
		}
		Difficulty GetDifficulty() const
		{
			return difficulty;
		}
		UiScreen GetScreen() const
		{
			return screen;
		}

	  private:
		void BuildFloor();
		void NextFloor();
		void ShowDifficulty();
		Difficulty difficulty = Difficulty::Normal;
		int selectedDifficulty = 1;
		int floorNumber = 1;
		int shards = 0;
		float nextFloorTime = 0.f;
		std::mt19937 random{std::random_device{}()};
		MazeGenerator::Map previousMaze;
		GameInterface ui;
		UiScreen screen = UiScreen::DifficultyMenu;
		int potions = 1;
		int initialEnemies = 0;
		int lastEnemies = 0;
		int lastHealth = 100;
		int selectedPauseAction = 0;
		sf::String notice;
		float noticeTime = 0.f;
		void Notify(const sf::String &text);
		int EnemiesAlive() const;
		std::unique_ptr<Player> player;
		std::vector<std::unique_ptr<Creeper>> normalCreepers;
		std::vector<std::unique_ptr<Creeper>> fastCreepers;
		std::vector<std::unique_ptr<Wall>> walls;
		std::unique_ptr<Music> music;
	};
}
