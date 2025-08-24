#include "include/Logger.h"

Logger& Logger::GetInstance()
{
	static Logger instance;
	return instance;
}

void Logger::Setup()
{
	AllocConsole();
	freopen_s(&_file, "CONOUT$", "w", stdout);
}

void Logger::Shutdown()
{
	FreeConsole();
	if (_file) fclose(_file);
}