#pragma once

#include <fstream>
#include <string>

namespace XYZEngine
{
	class Logger
	{
	  public:
		static Logger *Instance();

		void Initialize(const std::string &filename);
		void Info(const std::string &message);
		void Warning(const std::string &message);
		void Error(const std::string &message);

	  private:
		void Write(const char *level, const std::string &message);

		std::ofstream file;
	};
}
