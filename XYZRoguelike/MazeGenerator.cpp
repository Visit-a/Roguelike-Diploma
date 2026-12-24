#include "MazeGenerator.h"

#include <array>
#include <stdexcept>

namespace XYZRoguelike
{
	MazeGenerator::Map MazeGenerator::Generate(int width, int height, XYZEngine::Vector2Di start, std::mt19937 &random)
	{
		if (width < 4 || height < 4 || start.x <= 0 || start.x >= width || start.y <= 0 || start.y >= height ||
		    start.x % 2 == 0 || start.y % 2 == 0)
		{
			throw std::invalid_argument("Invalid maze size or start");
		}

		Map walls(height + 1, std::vector<bool>(width + 1, true));
		std::vector<XYZEngine::Vector2Di> path{start};
		walls[start.y][start.x] = false;
		const std::array<XYZEngine::Vector2Di, 4> directions{{{-2, 0}, {2, 0}, {0, -2}, {0, 2}}};

		while (!path.empty())
		{
			const auto current = path.back();
			std::array<XYZEngine::Vector2Di, 4> available;
			int count = 0;

			for (const auto &direction : directions)
			{
				const auto next = current + direction;
				if (next.x > 0 && next.x < width && next.y > 0 && next.y < height && walls[next.y][next.x])
				{
					available[count++] = next;
				}
			}

			if (count == 0)
			{
				path.pop_back();
				continue;
			}

			const auto next = available[std::uniform_int_distribution<int>(0, count - 1)(random)];
			walls[(current.y + next.y) / 2][(current.x + next.x) / 2] = false;
			walls[next.y][next.x] = false;
			path.push_back(next);
		}

		return walls;
	}
}
