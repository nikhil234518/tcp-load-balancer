#include "LoadBalancer.h"

#include "Logger.h"
#include "SocketUtils.h"

#include <arpa/inet.h>
#include <cerrno>
#include <cstring>
#include <thread>

using namespace std;
constexpr int BUFFER_SIZE = 4096;
/*=========================================================
                    Constructor
=========================================================*/

LoadBalancer::LoadBalancer(
    int port,
    SchedulingAlgorithm algorithm)
    :
    serverSocket(-1),
    listeningPort(port),
    running(false),

    backends(
        Config::loadBackends(
            "config.txt")),

    scheduler(
        backends,
        algorithm),

    statistics(
        backends),

    healthChecker(
        backends)
{
}

/*=========================================================
                        Start
=========================================================*/

bool LoadBalancer::start()
{
    if(!initializeServer())
        return false;

    running = true;

    healthChecker.start();

    Logger::info(
        "Load Balancer started.");

    return true;
}

/*=========================================================
                        Run
=========================================================*/

void LoadBalancer::run()
{
    acceptClients();
}

/*=========================================================
                Initialize Server
=========================================================*/

bool LoadBalancer::initializeServer()
{
    serverSocket =
        SocketUtils::createTCPSocket();

    if(serverSocket==-1)
        return false;

    if(!SocketUtils::enableReuseAddress(
            serverSocket))
    {
        return false;
    }

    serverAddress =
        SocketUtils::createAddress(
            "0.0.0.0",
            listeningPort);

    if(bind(
            serverSocket,
            (sockaddr*)&serverAddress,
            sizeof(serverAddress))==-1)
    {
        Logger::error(
            "Bind failed : "
            + string(strerror(errno)));

        SocketUtils::closeSocket(serverSocket);

        return false;
    }

    if(listen(serverSocket,50)==-1)
    {
        Logger::error(
            "Listen failed : "
            + string(strerror(errno)));

        SocketUtils::closeSocket(serverSocket);

        return false;
    }

    Logger::info(
        "Listening on port "
        + to_string(listeningPort));

    return true;
}

/*=========================================================
                        Stop
=========================================================*/

void LoadBalancer::stop()
{
    running = false;

    healthChecker.stop();

    SocketUtils::closeSocket(serverSocket);
}

/*=========================================================
                    Destructor
=========================================================*/

LoadBalancer::~LoadBalancer()
{
    stop();
}
/*=========================================================
                    Accept Clients
=========================================================*/

void LoadBalancer::acceptClients()
{
    Logger::info(
        "Waiting for incoming client connections...");

    while (running.load())
    {
        sockaddr_in clientAddress{};

        socklen_t clientLength =
            sizeof(clientAddress);

        int clientSocket =
            accept(
                serverSocket,
                (sockaddr*)&clientAddress,
                &clientLength);

        if (clientSocket == -1)
        {
            if (running.load())
            {
                if(errno != EBADF)
{
    Logger::warning(
        "accept() failed : "
        + string(strerror(errno)));
}
            }

            continue;
        }

        thread(
            &LoadBalancer::handleClient,
            this,
            clientSocket,
            clientAddress).detach();
    }
}

/*=========================================================
                    Handle Client
=========================================================*/

void LoadBalancer::handleClient(
    int clientSocket,
    sockaddr_in clientAddress)
{
    char clientIP[INET_ADDRSTRLEN];

    inet_ntop(
        AF_INET,
        &clientAddress.sin_addr,
        clientIP,
        sizeof(clientIP));

    Logger::info(
        "Accepted client "
        + string(clientIP)
        + ":"
        + to_string(ntohs(clientAddress.sin_port)));

    char buffer[4096];

    while (running.load())
    {
        int bytesReceived =
            SocketUtils::receiveMessage(
                clientSocket,
                buffer,
                sizeof(buffer));

        if (bytesReceived <= 0)
        {
            break;
        }

        string request(buffer);

        Logger::info(
            "Client Request : "
            + request);

        //------------------------------------------
        // Select Backend
        //------------------------------------------

        auto backend =
            scheduler.getNextBackend();

        if (backend == nullptr)
        {
            // SocketUtils::sendMessage(
            //     clientSocket,
            //     "No healthy backend available.");
            SocketUtils::sendMessage(
            clientSocket,
            string("No healthy backend available."));

            Logger::warning(
                "No backend available.");

            continue;
        }

        statistics.clientConnected(
            backend);

        //------------------------------------------
        // Connect to Backend
        //------------------------------------------

        int backendSocket =
            connectToBackend(
                backend);

        if (backendSocket == -1)
        {
            statistics.clientDisconnected(
                backend);

            SocketUtils::sendMessage(
                clientSocket,
                string("Unable to connect to backend."));

            continue;
        }

        //------------------------------------------
        // Forward Client Request
        //------------------------------------------

        if (!forwardRequest(
                backendSocket,
                request))
        {
            statistics.clientDisconnected(
                backend);

            SocketUtils::closeSocket(
                backendSocket);

            SocketUtils::sendMessage(
                clientSocket,
                string("Failed to forward request."));

            continue;
        }

        //------------------------------------------
        // Receive Backend Reply
        //------------------------------------------

        string backendReply =
            receiveBackendReply(
                backendSocket);

        SocketUtils::closeSocket(
            backendSocket);

        statistics.clientDisconnected(
            backend);

        if (backendReply.empty())
        {
            SocketUtils::sendMessage(
                clientSocket,
                string("Backend returned no response."));

            continue;
        }

        //------------------------------------------
        // Send Reply To Client
        //------------------------------------------

        SocketUtils::sendMessage(
            clientSocket,
            backendReply);

        Logger::info(
            "Reply forwarded to client.");
    }

    SocketUtils::closeSocket(
        clientSocket);

    Logger::info(
        "Client disconnected.");
}
/*=========================================================
                Connect To Backend
=========================================================*/

int LoadBalancer::connectToBackend(
    const shared_ptr<BackendServer>& backend)
{
    if (backend == nullptr)
    {
        return -1;
    }

    int backendSocket =
        SocketUtils::createTCPSocket();

    if (backendSocket == -1)
    {
        return -1;
    }

    sockaddr_in backendAddress =
        SocketUtils::createAddress(
            backend->ip,
            backend->port);

    if (!SocketUtils::connectSocket(
            backendSocket,
            backendAddress))
    {
        Logger::warning(
            "Failed to connect to backend "
            + backend->ip
            + ":"
            + to_string(backend->port));

        SocketUtils::closeSocket(
            backendSocket);

        return -1;
    }

    Logger::info(
        "Connected to backend "
        + backend->ip
        + ":"
        + to_string(backend->port));

    return backendSocket;
}

/*=========================================================
                Forward Request
=========================================================*/

bool LoadBalancer::forwardRequest(
    int backendSocket,
    const string& request)
{
    bool success =
        SocketUtils::sendMessage(
            backendSocket,
            request);

    if (!success)
    {
        Logger::warning(
            "Failed sending request to backend.");

        return false;
    }

    return true;
}

/*=========================================================
                Receive Backend Reply
=========================================================*/

string LoadBalancer::receiveBackendReply(
    int backendSocket)
{
    char buffer[BUFFER_SIZE];

    int bytesReceived =
        SocketUtils::receiveMessage(
            backendSocket,
            buffer,
            sizeof(buffer));

    if (bytesReceived <= 0)
    {
        Logger::warning(
            "Backend closed connection.");

        return "";
    }

    return string(buffer);
}