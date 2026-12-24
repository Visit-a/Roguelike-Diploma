#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "Creeper.h"

namespace XYZRoguelike
{
	class GameInterface
	{
	  public:
		void Load();
		void DrawPause(sf::RenderWindow &window, int selected) const;
		void DrawResult(sf::RenderWindow &window, bool won, int defeated, int total, int floor, int shards,
		                int seconds) const;
		void DrawDifficulty(sf::RenderWindow &window, int selected) const;
		void DrawEnemyNumber(sf::RenderWindow &window, float x, float y, int number) const;
		void DrawDamage(sf::RenderWindow &window, float x, float y, int damage, bool playerAttack, float opacity) const;
		sf::String BuffName(EnemyBuff buff) const;
		void DrawNotice(sf::RenderWindow &window, const sf::String &message, float timeLeft) const;
		void DrawInventory(sf::RenderWindow &window, int potions, int shards) const;
		void DrawHud(sf::RenderWindow &window, int hp, int stamina, int enemies, int floor, Difficulty difficulty,
		             const std::vector<sf::String> &buffs, float cooldownRemaining, float cooldown) const;

	  private:
		sf::Font font;
		sf::String DifficultyName(Difficulty difficulty) const;
		void Label(sf::RenderWindow &window, float x, float y, const sf::String &text, unsigned size,
		           sf::Color color = sf::Color::White) const;
		void Box(sf::RenderWindow &window, float x, float y, float width, float height, sf::Color color) const;
		void Bar(sf::RenderWindow &window, float x, float y, const sf::String &name, int value, sf::Color color) const;
	};
}
