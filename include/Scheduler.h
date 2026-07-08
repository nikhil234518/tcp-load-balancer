#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "BackendServer.h"

#include <memory>
#include <mutex>
#include <vector>

enum class SchedulingAlgorithm
{
    ROUND_ROBIN,
    LEAST_CONNECTIONS
};

class Scheduler
{
public:

    Scheduler(
        std::vector<std::shared_ptr<BackendServer>>& backendList,
        SchedulingAlgorithm algorithm =
            SchedulingAlgorithm::ROUND_ROBIN);

    // Returns the next healthy backend.
    // nullptr if none are available.
    std::shared_ptr<BackendServer> getNextBackend();

private:

    std::shared_ptr<BackendServer> roundRobin();

    std::shared_ptr<BackendServer> leastConnections();

private:

    std::vector<std::shared_ptr<BackendServer>>& backends;

    SchedulingAlgorithm algorithm;

    size_t currentIndex;

    std::mutex schedulerMutex;
};

#endif