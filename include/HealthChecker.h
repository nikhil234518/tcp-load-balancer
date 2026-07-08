#ifndef HEALTHCHECKER_H
#define HEALTHCHECKER_H

#include "BackendServer.h"

#include <atomic>
#include <memory>
#include <thread>
#include <vector>

class HealthChecker
{
public:

    explicit HealthChecker(
        std::vector<std::shared_ptr<BackendServer>>& backendList);

    void start();

    void stop();

    ~HealthChecker();

private:

    void run();

    bool checkBackend(
        const std::shared_ptr<BackendServer>& backend);

private:

    std::vector<std::shared_ptr<BackendServer>>& backends;

    std::thread workerThread;

    std::atomic<bool> running;
};

#endif