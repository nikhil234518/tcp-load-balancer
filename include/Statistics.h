#ifndef STATISTICS_H
#define STATISTICS_H

#include "BackendServer.h"

#include <memory>
#include <mutex>
#include <vector>

class Statistics
{
public:

    explicit Statistics(
        std::vector<std::shared_ptr<BackendServer>>& backendList);

    // Called when a request is assigned to a backend.
    void clientConnected(
        const std::shared_ptr<BackendServer>& backend);

    // Called after the request completes.
    void clientDisconnected(
        const std::shared_ptr<BackendServer>& backend);

    // Print current statistics.
    void printStatistics() const;

private:

    std::vector<std::shared_ptr<BackendServer>>& backends;

    mutable std::mutex statisticsMutex;
};

#endif