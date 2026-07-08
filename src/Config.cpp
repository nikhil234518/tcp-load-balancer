#include "Config.h"

#include "Logger.h"

#include <fstream>
#include <sstream>

using namespace std;

vector<shared_ptr<BackendServer>>
Config::loadBackends(const string& filename)
{
    vector<shared_ptr<BackendServer>> backends;

    ifstream file(filename);

    if (!file.is_open())
    {
        Logger::error(
            "Unable to open configuration file : "
            + filename);

        return backends;
    }

    string line;

    int lineNumber = 0;

    while (getline(file, line))
    {
        lineNumber++;

        // Ignore empty lines
       if(line.find_first_not_of(" \t")
    == string::npos)
{
    continue;
}

        // Ignore comments
        if (line[0] == '#')
            continue;

        stringstream ss(line);

        string ip;

        int port;

        ss >> ip >> port;

        if (ss.fail())
        {
            Logger::warning(
                "Invalid configuration at line "
                + to_string(lineNumber));

            continue;
        }

        backends.push_back(
            make_shared<BackendServer>(
                ip,
                port));

        Logger::info(
            "Loaded backend "
            + ip
            + ":"
            + to_string(port));
    }

    if (backends.empty())
    {
        Logger::warning(
            "No backend servers found in "
            + filename);
    }

    Logger::info(
        "Configuration loaded successfully.");

    return backends;
}