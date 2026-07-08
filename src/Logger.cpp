#include "Logger.h"

#include <chrono>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>

using namespace std;

mutex Logger::logMutex;

string Logger::getCurrentTime()
{
    auto now = chrono::system_clock::now();

    time_t currentTime =
        chrono::system_clock::to_time_t(now);

    tm localTime{};

#ifdef _WIN32
    localtime_s(&localTime, &currentTime);
#else
    localtime_r(&currentTime, &localTime);
#endif

    stringstream ss;

    ss << put_time(
        &localTime,
        "%Y-%m-%d %H:%M:%S");

    return ss.str();
}

void Logger::log(
    Level level,
    const string& message)
{
    lock_guard<mutex> lock(logMutex);

    string prefix;

    switch(level)
    {
        case Level::INFO:
            prefix = "[INFO]";
            break;

        case Level::WARNING:
            prefix = "[WARNING]";
            break;

        case Level::ERROR:
            prefix = "[ERROR]";
            break;
    }

   ostream& out =
    (level == Level::ERROR)
        ? cerr
        : cout;

out
    << "["
    << getCurrentTime()
    << "] "
    << prefix
    << " "
    << message
    << endl;
}

void Logger::info(
    const string& message)
{
    log(Level::INFO, message);
}

void Logger::warning(
    const string& message)
{
    log(Level::WARNING, message);
}

void Logger::error(
    const string& message)
{
    log(Level::ERROR, message);
}