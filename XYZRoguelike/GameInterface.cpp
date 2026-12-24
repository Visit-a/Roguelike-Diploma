#include "GameInterface.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace XYZRoguelike
{
	void GameInterface::Load()
	{
		if (!font.loadFromFile("Resources/Fonts/Roboto-Regular.ttf"))
			throw std::runtime_error("Missing Resources/Fonts/Roboto-Regular.ttf");
	}

	void GameInterface::Box(sf::RenderWindow &window, float x, float y, float w, float h, sf::Color color) const
	{
		sf::RectangleShape box({w, h});
		box.setPosition(x, y);
		box.setFillColor(color);
		window.draw(box);
	}

	void GameInterface::Label(sf::RenderWindow &window, float x, float y, const sf::String &caption, unsigned size,
	                          sf::Color color) const
	{
		sf::Text text(caption, font, size);
		text.setPosition(x, y);
		text.setFillColor(color);
		window.draw(text);
	}

	void GameInterface::Bar(sf::RenderWindow &window, float x, float y, const sf::String &name, int value,
	                        sf::Color color) const
	{
		value = std::clamp(value, 0, 100);
		Label(window, x, y, name, 16);
		Box(window, x + 130, y + 6, 137, 10, {50, 62, 70});
		Box(window, x + 130, y + 6, 137.f * value / 100.f, 10, color);
		Label(window, x + 278, y, std::to_string(value), 16);
	}

	void GameInterface::DrawInventory(sf::RenderWindow &window, int potions, int shards) const
	{
		Box(window, 0, 0, 1280, 720, {7, 13, 17, 165});
		Box(window, 306, 147, 668, 428, {24, 38, 44});
		Box(window, 306, 147, 668, 4, {98, 215, 187});
		Label(window, 340, 175, L"Рюкзак", 34);
		Label(window, 341, 230, L"ПРЕДМЕТ", 15, {165, 190, 188});
		Label(window, 826, 230, L"КОЛ-ВО", 15, {165, 190, 188});

		const sf::String names[] = {L"Короткий меч", L"Зелье здоровья", L"Осколок кристалла"};
		const int amounts[] = {1, potions, shards};
		for (int i = 0; i < 3; ++i)
		{
			float y = 266.f + i * 64.f;
			Box(window, 338, y, 600, 56, {34, 50, 56});
			Label(window, 419, y + 11, names[i], 22);
			Label(window, 862, y + 11, std::to_string(amounts[i]), 22);
			if (i == 0) // Sword: blade, guard and grip.
			{
				Box(window, 368, y + 7, 7, 26, {207, 220, 226});
				Box(window, 358, y + 33, 27, 4, {235, 181, 92});
				Box(window, 368, y + 37, 7, 10, {188, 143, 78});
			}
			else if (i == 1) // Potion bottle.
			{
				Box(window, 366, y + 8, 12, 12, {235, 203, 141});
				Box(window, 358, y + 21, 28, 24, {209, 94, 103});
				Box(window, 362, y + 25, 4, 9, {255, 201, 202});
			}
			else
			{
				sf::CircleShape shard(17, 4);
				shard.setPosition(355, y + 10);
				shard.setFillColor({110, 211, 198});
				window.draw(shard);
			}
		}
		Label(window, 340, 474, L"H  Выпить зелье (+35 HP)", 18, {150, 223, 199});
		Label(window, 340, 517, L"I / Tab / Esc  Закрыть рюкзак", 17);
	}

	sf::String GameInterface::DifficultyName(Difficulty difficulty) const
	{
		const sf::String names[] = {L"Легко", L"Нормально", L"Сложно", L"Непредсказуемо"};
		return names[static_cast<int>(difficulty)];
	}

	sf::String GameInterface::BuffName(EnemyBuff buff) const
	{
		const sf::String names[] = {L"Без усиления", L"Здоровье +25 HP", L"Урон +4", L"Скорость +30"};
		return names[static_cast<int>(buff)];
	}

	void GameInterface::DrawDifficulty(sf::RenderWindow &window, int selected) const
	{
		Box(window, 0, 0, 1280, 720, {19, 28, 31});
		Box(window, 270, 80, 740, 558, {24, 38, 44});
		Box(window, 270, 80, 740, 5, {98, 215, 187});
		Label(window, 310, 109, L"ЛАБИРИНТ", 40, {98, 215, 187});
		Label(window, 310, 167, L"Выбери сложность", 25);
		Label(window, 311, 205, L"Побеждай крипперов и переходи на новые этажи.", 18, {166, 192, 189});
		const sf::String descriptions[] = {L"Слабые и медленные враги", L"Обычные правила боя",
		                                   L"Больше здоровья, урона и скорости", L"Случайный баф у каждого врага"};
		for (int i = 0; i < 4; ++i)
		{
			float y = 247.f + i * 75.f;
			Box(window, 310, y, 660, 66, i == selected ? sf::Color(52, 97, 91) : sf::Color(33, 48, 54));
			Label(window, 331, y + 6, DifficultyName(static_cast<Difficulty>(i)), 23);
			Label(window, 332, y + 36, descriptions[i], 17, {184, 209, 205});
		}
		Label(window, 311, 572, L"Вверх / вниз   Выбор      Enter   Начать      Esc   Выход", 18);
	}

	void GameInterface::DrawEnemyNumber(sf::RenderWindow &window, float x, float y, int number) const
	{
		Box(window, x - 12, y - 51, 24, 22, {27, 38, 42, 230});
		Label(window, x - 6, y - 51, std::to_string(number), 17, {255, 215, 130});
	}

	void GameInterface::DrawDamage(sf::RenderWindow &window, float x, float y, int damage, bool playerAttack,
	                               float opacity) const
	{
		sf::Color color = playerAttack ? sf::Color(255, 227, 120) : sf::Color(255, 100, 91);
		color.a = static_cast<sf::Uint8>(255.f * opacity);
		float top = y - 78.f - 20.f * (1.f - opacity);
		sf::String text = "-" + std::to_string(damage);
		Label(window, x - 13, top + 2, text, 22, {8, 15, 17, color.a});
		Label(window, x - 15, top, text, 22, color);
	}

	void GameInterface::DrawPause(sf::RenderWindow &window, int selected) const
	{
		Box(window, 0, 0, 1280, 720, {7, 13, 17, 180});
		Box(window, 400, 136, 480, 448, {24, 38, 44});
		Box(window, 400, 136, 480, 4, {98, 215, 187});
		Label(window, 437, 162, L"Пауза", 36);
		Label(window, 438, 215, L"Бой остановлен", 18, {166, 192, 189});
		const sf::String actions[] = {L"Продолжить", L"Начать заново", L"Выбрать сложность", L"Выход"};
		for (int i = 0; i < 4; ++i)
		{
			float y = 262.f + i * 58;
			Box(window, 436, y, 408, 48, i == selected ? sf::Color(52, 97, 91) : sf::Color(33, 48, 54));
			Label(window, 456, y + 8, actions[i], 22);
		}
		Label(window, 438, 516, L"Вверх / вниз   Выбор     Enter   ОК", 17);
	}

	void GameInterface::DrawResult(sf::RenderWindow &window, bool won, int defeated, int total, int floor, int shards,
	                               int seconds) const
	{
		Box(window, 0, 0, 1280, 720, {7, 13, 17, 185});
		Box(window, 340, 178, 600, 364, {24, 38, 44});
		auto accent = won ? sf::Color(98, 215, 187) : sf::Color(232, 127, 108);
		Box(window, 340, 178, 600, 5, accent);
		Label(window, 375, 210, won ? L"Победа!" : L"Поражение", 38, accent);
		Label(window, 375, 273, sf::String(L"Этаж ") + std::to_string(floor) + (won ? L" пройден!" : L": герой погиб."),
		      24);
		Label(window, 375, 321,
		      sf::String(L"Побеждено: ") + std::to_string(defeated) + " / " + std::to_string(total) + L"    Осколки: " +
		          std::to_string(shards),
		      19);
		if (won)
		{
			Label(window, 375, 367, sf::String(L"Следующий этаж через ") + std::to_string(std::max(0, seconds)) + L" с",
			      22, accent);
			Label(window, 375, 412, L"На новом этаже восстановятся HP, силы и зелье.", 17);
			Label(window, 375, 482, L"Enter   Далее      Esc   Выбор сложности", 18);
		}
		else
		{
			Label(window, 375, 367, L"Новая попытка начнётся с первого этажа.", 20);
			Label(window, 375, 482, L"Enter / R   Заново    Esc   Выбор сложности", 18);
		}
	}

	void GameInterface::DrawNotice(sf::RenderWindow &window, const sf::String &message, float timeLeft) const
	{
		float opacity = std::min(timeLeft / 0.4f, 1.f);
		sf::Uint8 alpha = static_cast<sf::Uint8>(240 * opacity);
		Box(window, 20, 205, 595, 43, {26, 42, 48, alpha});
		Box(window, 20, 205, 4, 43, {98, 215, 187, alpha});
		Label(window, 36, 213, message, 18, {230, 243, 240, alpha});
	}

	void GameInterface::DrawHud(sf::RenderWindow &window, int hp, int stamina, int enemies, int floor,
	                            Difficulty difficulty, const std::vector<sf::String> &buffs, float cooldownRemaining,
	                            float cooldown) const
	{
		float height = difficulty == Difficulty::Unpredictable ? 185.f : 100.f;
		Box(window, 815, 18, 443, height, {18, 29, 34, 235});
		Box(window, 815, 18, 4, height, {232, 183, 103});
		Label(window, 837, 27, sf::String(L"Этаж ") + std::to_string(floor) + L"  |  " + DifficultyName(difficulty), 20,
		      {232, 183, 103});
		Label(window, 837, 64, L"Цель: победи всех крипперов", 22);

		if (difficulty == Difficulty::Unpredictable)
		{
			Label(window, 837, 102, L"Усиления живых врагов:", 16, {232, 183, 103});
			float y = 130.f;
			for (const auto &buff : buffs)
			{
				Label(window, 837, y, buff, 16);
				y += 21.f;
			}
		}

		Box(window, 20, 18, 336, 175, {18, 29, 34, 235});
		Box(window, 20, 18, 4, 175, {98, 215, 187});
		Label(window, 39, 26, L"Персонаж", 18, {118, 224, 199});
		Bar(window, 39, 55, L"Здоровье", hp, {239, 110, 97});
		Bar(window, 39, 82, L"Выносливость", stamina, {94, 206, 173});
		const bool ready = cooldownRemaining <= 0.f && stamina >= 20 && hp > 0;
		const float progress = cooldown > 0.f ? std::clamp(1.f - cooldownRemaining / cooldown, 0.f, 1.f) : 1.f;
		Label(window, 39, 109, L"КД удара", 16);
		Box(window, 169, 116, 121, 10, {50, 62, 70});
		Box(window, 169, 116, 121.f * progress, 10, ready ? sf::Color(98, 215, 187) : sf::Color(232, 183, 103));

		if (cooldownRemaining > 0.f)
		{
			// Round up: the display must not say zero until the attack is actually ready.
			int hundredths = static_cast<int>(std::ceil(cooldownRemaining * 100.f));
			sf::String time = std::to_string(hundredths / 100) + "." + (hundredths % 100 < 10 ? "0" : "") +
			                  std::to_string(hundredths % 100);
			Label(window, 300, 109, time + L" с", 14);
		}
		else
			Label(window, 300, 109, ready ? L"Готов" : L"—", 14);

		Label(window, 39, 138, sf::String(L"Врагов осталось: ") + std::to_string(enemies), 15);
		Label(window, 39, 163, stamina < 20 ? L"Мало сил для удара" : L"Пробел — удар", 15,
		      stamina < 20 ? sf::Color(232, 183, 103) : sf::Color(166, 192, 189));
		Box(window, 20, 651, 731, 48, {18, 29, 34, 228});
		Label(window, 40, 662, L"WASD / Стрелки   Ходьба      Пробел   Атака      I   Рюкзак      Esc   Пауза", 18);
	}
}
