#ifndef SOCKETUTILS_H
#define SOCKETUTILS_H

#include <netinet/in.h>
#include <string>

class SocketUtils
{
public:

    // Create a TCP socket
    static int createTCPSocket();

    // Enable SO_REUSEADDR
    static bool enableReuseAddress(int socketFD);

    // Create IPv4 socket address
    static sockaddr_in createAddress(
        const std::string& ip,
        int port);

    // Connect socket to remote server
    static bool connectSocket(
        int socketFD,
        const sockaddr_in& address);

    // Send complete message
    static bool sendMessage(
        int socketFD,
        const std::string& message);

    // Receive message
    static int receiveMessage(
        int socketFD,
        char* buffer,
        int bufferSize);

    // Close socket safely
    static void closeSocket(
        int& socketFD);
};

#endif