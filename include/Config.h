#ifndef CONFIG_H
#define CONFIG_H

#include "BackendServer.h"

#include <memory>
#include <string>
#include <vector>

class Config
{
public:

    // Reads config.txt and returns all backend servers.
    static std::vector<std::shared_ptr<BackendServer>>
    loadBackends(const std::string& filename);
};

#endif