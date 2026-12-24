#pragma once
#ifndef NOMINMAX
#define NOMINMAX
#endif

#include "SFML/Graphics.hpp"
#include "Scene.h"

namespace XYZEngine
{
	class Engine
	{
	  public:
		Engine(const Engine &app) = delete;
		Engine &operator=(const Engine &) = delete;

		static Engine *Instance();

		void Run(Scene &scene);

	  private:
		Engine();
		~Engine() = default;
	};
}