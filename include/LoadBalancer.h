#ifndef LOADBALANCER_H
#define LOADBALANCER_H

#include "BackendServer.h"
#include "Config.h"
#include "HealthChecker.h"
#include "Scheduler.h"
#include "Statistics.h"

#include <atomic>
#include <memory>
#include <netinet/in.h>
#include <string>
#include <vector>

class LoadBalancer
{
public:

    LoadBalancer(
        int port,
        SchedulingAlgorithm algorithm =
            SchedulingAlgorithm::ROUND_ROBIN);

    bool start();

    void run();

    void stop();

    ~LoadBalancer();

private:

    //-----------------------------------
    // Server Initialization
    //-----------------------------------

    bool initializeServer();

    //-----------------------------------
    // Client Handling
    //-----------------------------------

    void acceptClients();

    void handleClient(
        int clientSocket,
        sockaddr_in clientAddress);

    //-----------------------------------
    // Backend Communication
    //-----------------------------------

    int connectToBackend(
        const std::shared_ptr<BackendServer>& backend);

    bool forwardRequest(
        int backendSocket,
        const std::string& request);

    std::string receiveBackendReply(
        int backendSocket);

private:

    //-----------------------------------
    // Server
    //-----------------------------------

    int serverSocket;

    int listeningPort;

    sockaddr_in serverAddress{};

    std::atomic<bool> running;

    //-----------------------------------
    // Components
    //-----------------------------------

    std::vector<std::shared_ptr<BackendServer>>
        backends;

    Scheduler scheduler;

    Statistics statistics;

    HealthChecker healthChecker;
};

#endif