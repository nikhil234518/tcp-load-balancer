#include "Backend.h"

#include "Logger.h"
#include "SocketUtils.h"

#include <arpa/inet.h>
#include <cerrno>
#include <cstring>
#include <thread>
#include <sstream>
using namespace std;

/*=========================================================
                    Constructor
=========================================================*/

Backend::Backend(
    int port,
    const string& name)
    :
    serverSocket(-1),
    port(port),
    backendName(name),
    running(false)
{
}

/*=========================================================
                        Start
=========================================================*/

bool Backend::start()
{
    serverSocket =
        SocketUtils::createTCPSocket();

    if(serverSocket==-1)
        return false;

    if(!SocketUtils::enableReuseAddress(serverSocket))
        return false;

    serverAddress =
        SocketUtils::createAddress(
            "0.0.0.0",
            port);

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

    if(listen(serverSocket,20)==-1)
    {
        Logger::error(
            "Listen failed : "
            + string(strerror(errno)));

        SocketUtils::closeSocket(serverSocket);

        return false;
    }

    running = true;

    Logger::info(
        backendName
        + " listening on port "
        + to_string(port));

    return true;
}

/*=========================================================
                        Run
=========================================================*/

void Backend::run()
{
    acceptClients();
}
/*=========================================================
                Accept Clients
=========================================================*/

void Backend::acceptClients()
{
    while(running.load())
    {
        sockaddr_in clientAddress{};

        socklen_t clientLength =
            sizeof(clientAddress);

        int clientSocket =
            accept(
                serverSocket,
                (sockaddr*)&clientAddress,
                &clientLength);

        if(clientSocket==-1)
        {
            if(running.load())
            {
                if(errno != EBADF)
{
    Logger::warning(
        "accept() failed.");
}
            }

            continue;
        }

        thread(
            &Backend::handleClient,
            this,
            clientSocket,
            clientAddress).detach();
    }
}
/*=========================================================
                Handle Client
=========================================================*/

void Backend::handleClient(
    int clientSocket,
    sockaddr_in clientAddress)
{
    char ip[INET_ADDRSTRLEN];

    inet_ntop(
        AF_INET,
        &clientAddress.sin_addr,
        ip,
        sizeof(ip));

    Logger::info(
        backendName
        + " accepted client "
        + string(ip));

    char buffer[4096];

    while(true)
    {
        int bytesReceived =
            SocketUtils::receiveMessage(
                clientSocket,
                buffer,
                sizeof(buffer));

        if(bytesReceived<=0)
            break;

        string request(buffer);

        string reply =
            processRequest(request);

        if(!SocketUtils::sendMessage(
                clientSocket,
                reply))
        {
            break;
        }
    }

    SocketUtils::closeSocket(clientSocket);

    Logger::info(
        backendName
        + " client disconnected.");
}
/*=========================================================
                Process Request
=========================================================*/

string Backend::processRequest(
    const string& request)
{
   stringstream ss;

ss
    << "["
    << backendName
    << "] "
    << request;

return ss.str();
}

/*=========================================================
                        Stop
=========================================================*/

void Backend::stop()
{
    running = false;

    SocketUtils::closeSocket(serverSocket);
}

/*=========================================================
                    Destructor
=========================================================*/

Backend::~Backend()
{
    stop();
}