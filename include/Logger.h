#ifndef LOGGER_H
#define LOGGER_H

#include <mutex>
#include <string>

class Logger
{
public:

    enum class Level
    {
        INFO,
        WARNING,
        ERROR
    };

    static void info(const std::string& message);

    static void warning(const std::string& message);

    static void error(const std::string& message);

private:

    static void log(
        Level level,
        const std::string& message);

    static std::string getCurrentTime();

    static std::mutex logMutex;
};

#endif