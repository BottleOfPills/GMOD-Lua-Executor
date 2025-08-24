#pragma once

#include <Windows.h>
#include <iostream>
#include <print>

class Logger
{
public:
    static Logger& GetInstance();

    void Setup();
    void Shutdown();

    void Log(const char* format)
    {
        std::cout << format << std::endl;
    }

    template<typename T, typename... Args>
    void Log(const char* format, T value, Args... rest)
    {
        while (*format)
        {
            if (*format == '{' && *(format + 1) == '}')
            {
                std::cout << value;

                Log(format + 2, rest...);
                return;
            }

            std::cout << *format;
            format++;
        }
        std::cout << std::endl;
    }

private:
    Logger() = default;
    ~Logger() = default;
    Logger(const Logger& other) = delete;

    FILE* _file;
};