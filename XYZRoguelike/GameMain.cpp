// ©2023, XYZ School. All rights reserved.
// Authored by Aleksandr Rybalka (polterageist@gmail.com)

#include "DeveloperLevel.h"
#include <Engine.h>
#include <Logger.h>
#include <ResourceSystem.h>
#include <filesystem>
#include <stdexcept>
#include <windows.h>

using namespace XYZEngine;
using namespace XYZRoguelike;

namespace
{
	void SetResourceDirectory()
	{
		wchar_t path[32768]{};
		const DWORD length = GetModuleFileNameW(nullptr, path, static_cast<DWORD>(std::size(path)));
		if (length == 0 || length >= std::size(path))
		{
			throw std::runtime_error("Could not locate the game executable");
		}

		std::filesystem::current_path(std::filesystem::path(path).parent_path());
	}

	void LoadCharacterTexture(const std::string &name, const std::string &path, sf::Color fallbackColor)
	{
		auto resources = ResourceSystem::Instance();
		try
		{
			resources->LoadTexture(name, path);
		}
		catch (const std::runtime_error &error)
		{
			Logger::Instance()->Error(error.what());
			resources->CreateFallbackTexture(name, fallbackColor);
			Logger::Instance()->Warning("Continuing with a substitute texture for " + name);
		}
	}

	void LoadResources()
	{
		auto resources = ResourceSystem::Instance();
		auto logger = Logger::Instance();
		LoadCharacterTexture("ball", "Resources/Textures/ball.png", sf::Color::Green);
		LoadCharacterTexture("enemy", "Resources/Textures/HW10Enemy.png", sf::Color::Red);

		try
		{
			resources->LoadTextureMap("level_walls", "Resources/TextureMaps/Wall.png", {16, 16}, 48, false);
		}
		catch (const std::runtime_error &error)
		{
			logger->Error(error.what());
			resources->CreateFallbackTexture("wall_fallback", sf::Color(105, 108, 116));
			logger->Warning("Continuing with substitute wall tiles");
		}

		try
		{
			resources->LoadSound("music", "Resources/Sounds/DungeonLoop.wav");
		}
		catch (const std::runtime_error &error)
		{
			logger->Error(error.what());
			logger->Warning("Continuing without background music");
		}
	}
}

int main()
{
	auto logger = Logger::Instance();
	try
	{
		SetResourceDirectory();
	}
	catch (const std::exception &error)
	{
		logger->Warning(error.what());
	}

	logger->Initialize("game.log");
	logger->Info("Roguelike started");

	sf::RenderWindow window;
	auto resources = ResourceSystem::Instance();
	DeveloperLevel developerLevel;
	try
	{
		window.create(sf::VideoMode(1280, 720), "XYZ Roguelike | Labyrinth");
		if (!window.isOpen())
		{
			throw std::runtime_error("Could not open the game window");
		}

		RenderSystem::Instance()->SetMainWindow(&window);
		LoadResources();
		window.setKeyRepeatEnabled(false);
		developerLevel.LoadInterface();
		developerLevel.Start();
		window.setVerticalSyncEnabled(true);
		Engine::Instance()->Run(developerLevel);
	}
	catch (const std::exception &error)
	{
		logger->Error(std::string("Game cannot continue: ") + error.what());
		developerLevel.Stop();
		resources->Clear();
		return 1;
	}

	developerLevel.Stop();
	resources->Clear();
	logger->Info("Roguelike finished");
	return 0;
}
