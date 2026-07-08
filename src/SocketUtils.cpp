#include "SocketUtils.h"

#include "Logger.h"

#include <arpa/inet.h>
#include <cerrno>
#include <cstring>
#include <sys/socket.h>
#include <unistd.h>

using namespace std;

/*=========================================================
                Create TCP Socket
=========================================================*/

int SocketUtils::createTCPSocket()
{
    int socketFD =
        socket(
            AF_INET,
            SOCK_STREAM,
            0);

    if(socketFD==-1)
    {
        Logger::error(
            "Socket creation failed : "
            + string(strerror(errno)));
    }

    return socketFD;
}

/*=========================================================
                SO_REUSEADDR
=========================================================*/

bool SocketUtils::enableReuseAddress(
    int socketFD)
{
    int option = 1;

    if(
        setsockopt(
            socketFD,
            SOL_SOCKET,
            SO_REUSEADDR,
            &option,
            sizeof(option)
        ) == -1)
    {
        Logger::error(
            "setsockopt() failed : "
            + string(strerror(errno)));

        return false;
    }

    return true;
}

/*=========================================================
                Create Address
=========================================================*/

sockaddr_in SocketUtils::createAddress(
    const string& ip,
    int port)
{
    sockaddr_in address{};

    address.sin_family = AF_INET;

    address.sin_port = htons(port);

    if(ip=="0.0.0.0")
    {
        address.sin_addr.s_addr = INADDR_ANY;
    }
    else
    {
        if(
            inet_pton(
                AF_INET,
                ip.c_str(),
                &address.sin_addr
            )<=0)
        {
            Logger::error(
                "Invalid IP Address : "
                + ip);
        }
    }

    return address;
}

/*=========================================================
                Connect Socket
=========================================================*/

bool SocketUtils::connectSocket(
    int socketFD,
    const sockaddr_in& address)
{
    return
        connect(
            socketFD,
            (sockaddr*)&address,
            sizeof(address)
        ) != -1;
}

/*=========================================================
                Send Complete Message
=========================================================*/

bool SocketUtils::sendMessage(
    int socketFD,
    const string& message)
{
    size_t totalSent = 0;

    while(totalSent < message.size())
    {
        ssize_t bytesSent =
            send(
                socketFD,
                message.c_str()+totalSent,
                message.size()-totalSent,
                0);

        if(bytesSent<=0)
        {
            return false;
        }

        totalSent += bytesSent;
    }

    return true;
}

/*=========================================================
                Receive Message
=========================================================*/

int SocketUtils::receiveMessage(
    int socketFD,
    char* buffer,
    int bufferSize)
{
    int bytesReceived =
        recv(
            socketFD,
            buffer,
            bufferSize - 1,
            0);

    if(bytesReceived == -1)
    {
        Logger::warning(
            "recv() failed : "
            + string(strerror(errno)));

        return -1;
    }

    buffer[bytesReceived] = '\0';

    return bytesReceived;
}

/*=========================================================
                Close Socket
=========================================================*/

void SocketUtils::closeSocket(
    int& socketFD)
{
    if(socketFD!=-1)
    {
        close(socketFD);
        socketFD=-1;
    }
}