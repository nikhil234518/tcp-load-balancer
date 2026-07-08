#ifndef BACKENDSERVER_H
#define BACKENDSERVER_H

#include <atomic>
#include <string>

/*
 * Represents one backend server.
 *
 * This structure is shared between:
 *  - Scheduler
 *  - HealthChecker
 *  - Statistics
 *  - LoadBalancer
 *
 * All runtime state is stored here.
 */
struct BackendServer
{
    // Backend IP address
    std::string ip;

    // Backend listening port
    int port;

    // Health status
    std::atomic<bool> alive;

    // Current active client connections
    std::atomic<int> activeConnections;

    // Total requests handled
    std::atomic<long long> totalRequests;

    BackendServer(
        const std::string& backendIP,
        int backendPort)
        :
        ip(backendIP),
        port(backendPort),
        alive(true),
        activeConnections(0),
        totalRequests(0)
    {
    }

    // Prevent accidental copying because std::atomic
    // members are not copyable.
    BackendServer(const BackendServer&) = delete;
    BackendServer& operator=(const BackendServer&) = delete;
};

#endif