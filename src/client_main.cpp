#include "Logger.h"
#include "SocketUtils.h"

#include <iostream>
#include <string>

using namespace std;

int main()
{
    int clientSocket =
        SocketUtils::createTCPSocket();

    if(clientSocket==-1)
    {
        return 1;
    }

    sockaddr_in serverAddress =
        SocketUtils::createAddress(
            "127.0.0.1",
            8080);

    if(!SocketUtils::connectSocket(
            clientSocket,
            serverAddress))
    {
        Logger::error(
            "Unable to connect to Load Balancer.");

        SocketUtils::closeSocket(
            clientSocket);

        return 1;
    }

    Logger::info(
        "Connected to Load Balancer.");

    while(true)
    {
        cout
            << "\nMessage (exit to quit): ";

        string message;

        getline(cin, message);

        if(message=="exit")
            break;

        if(message.empty())
            continue;

        if(!SocketUtils::sendMessage(
                clientSocket,
                message))
        {
            Logger::error(
                "Send failed.");

            break;
        }

        char buffer[4096];

        int bytesReceived =
            SocketUtils::receiveMessage(
                clientSocket,
                buffer,
                sizeof(buffer));

        if(bytesReceived<=0)
        {
            Logger::warning(
                "Connection closed.");

            break;
        }

        cout
            << "\nServer : "
            << buffer
            << endl;
    }

    SocketUtils::closeSocket(
        clientSocket);

    Logger::info(
        "Client terminated.");

    return 0;
}