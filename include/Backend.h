#ifndef BACKEND_H
#define BACKEND_H

#include <atomic>
#include <netinet/in.h>
#include <string>

class Backend
{
public:

    Backend(
        int port,
        const std::string& name);

    bool start();

    void run();

    void stop();

    ~Backend();

private:

    void acceptClients();

    void handleClient(
        int clientSocket,
        sockaddr_in clientAddress);

    std::string processRequest(
        const std::string& request);

private:

    int serverSocket;

    int port;

    std::string backendName;

    sockaddr_in serverAddress{};

    std::atomic<bool> running;
};

#endif