#include "Backend.h"

#include "Logger.h"

#include <cstdlib>

using namespace std;

int main(
    int argc,
    char* argv[])
{
    if(argc!=3)
    {
        Logger::error(
            "Usage: ./backend <port> <name>");

        return 1;
    }

    int port =
        atoi(argv[1]);

    string backendName =
        argv[2];

    Backend backend(
        port,
        backendName);

    if(!backend.start())
        return 1;

    backend.run();

    return 0;
}