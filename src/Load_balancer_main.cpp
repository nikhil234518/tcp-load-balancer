#include "LoadBalancer.h"

#include "Logger.h"

#include <csignal>

using namespace std;

static LoadBalancer* gLoadBalancer = nullptr;

/*
 * Handle Ctrl + C
 */
void signalHandler(int)
{
    Logger::info(
        "Stopping Load Balancer...");

    if(gLoadBalancer)
    {
        gLoadBalancer->stop();
    }
}

int main()
{
    signal(SIGINT, signalHandler);

    LoadBalancer loadBalancer(
        8080,
        SchedulingAlgorithm::ROUND_ROBIN);

    gLoadBalancer = &loadBalancer;

    if(!loadBalancer.start())
    {
        Logger::error(
            "Failed to start Load Balancer.");

        return 1;
    }

    loadBalancer.run();

    return 0;
}