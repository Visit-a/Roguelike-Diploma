#include "pch.h"
#include "Logger.h"
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace XYZEngine
{
	Logger *Logger::Instance()
	{
		static Logger logger;
		return &logger;
	}

	void Logger::Initialize(const std::string &filename)
	{
		file.close();
		file.clear();
		file.open(filename, std::ios::app);
		if (!file)
		{
			Warning("Could not open log file: " + filename + ". Logging to console only.");
		}
	}

	void Logger::Info(const std::string &message)
	{
		Write("INFO", message);
	}

	void Logger::Warning(const std::string &message)
	{
		Write("WARNING", message);
	}

	void Logger::Error(const std::string &message)
	{
		Write("ERROR", message);
	}

	void Logger::Write(const char *level, const std::string &message)
	{
		const auto now = std::time(nullptr);
		std::tm time{};
		localtime_s(&time, &now);
		std::ostringstream line;
		line << std::put_time(&time, "%Y-%m-%d %H:%M:%S") << " [" << level << "] " << message;
		std::cout << line.str() << std::endl;
		if (file)
		{
			file << line.str() << std::endl;
		}
	}
}
