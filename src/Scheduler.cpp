#include "Scheduler.h"

#include <limits>

using namespace std;

Scheduler::Scheduler(
    vector<shared_ptr<BackendServer>>& backendList,
    SchedulingAlgorithm algorithm)
    :
    backends(backendList),
    algorithm(algorithm),
    currentIndex(0)
{
}

shared_ptr<BackendServer>
Scheduler::getNextBackend()
{
    lock_guard<mutex> lock(schedulerMutex);

    switch (algorithm)
    {
        case SchedulingAlgorithm::ROUND_ROBIN:
            return roundRobin();

        case SchedulingAlgorithm::LEAST_CONNECTIONS:
            return leastConnections();

        default:
            return nullptr;
    }
}

shared_ptr<BackendServer>
Scheduler::roundRobin()
{
    if (backends.empty())
        return nullptr;

    size_t checked = 0;

    while (checked < backends.size())
    {
        auto backend = backends[currentIndex];

        currentIndex =
            (currentIndex + 1) % backends.size();

        checked++;

        if (backend->alive.load())
        {
            return backend;
        }
    }

    return nullptr;
}

shared_ptr<BackendServer>
Scheduler::leastConnections()
{
    shared_ptr<BackendServer> selected = nullptr;

    int minimumConnections =
        numeric_limits<int>::max();

    for (const auto& backend : backends)
    {
        if (!backend->alive.load())
            continue;

        int current =
            backend->activeConnections.load();

        if (current < minimumConnections)
        {
            minimumConnections = current;
            selected = backend;
        }
    }

    return selected;
}