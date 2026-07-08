#include "HealthChecker.h"

#include "Logger.h"
#include "SocketUtils.h"

#include <arpa/inet.h>
#include <chrono>
#include <sys/socket.h>
#include <unistd.h>

using namespace std;

/*=========================================================
                    Constructor
=========================================================*/

HealthChecker::HealthChecker(
    vector<shared_ptr<BackendServer>>& backendList)
    :
    backends(backendList),
    running(false)
{
}

/*=========================================================
                    Start
=========================================================*/

void HealthChecker::start()
{
    if (running.load())
        return;

    running = true;

    workerThread = thread(
        &HealthChecker::run,
        this);
}

/*=========================================================
                    Stop
=========================================================*/

void HealthChecker::stop()
{
    running = false;

    if (workerThread.joinable())
    {
        workerThread.join();
    }
}

/*=========================================================
                    Destructor
=========================================================*/

HealthChecker::~HealthChecker()
{
    stop();
}

/*=========================================================
                Backend Health Check
=========================================================*/

bool HealthChecker::checkBackend(
    const shared_ptr<BackendServer>& backend)
{
    int socketFD =
        socket(
            AF_INET,
            SOCK_STREAM,
            0);

    if (socketFD == -1)
        return false;

    sockaddr_in address =
        SocketUtils::createAddress(
            backend->ip,
            backend->port);

    bool connected =
        SocketUtils::connectSocket(
            socketFD,
            address);

    close(socketFD);

    return connected;
}

/*=========================================================
                Background Thread
=========================================================*/

void HealthChecker::run()
{
    Logger::info(
        "Health checker started.");

    while (running.load())
    {
        for (auto& backend : backends)
        {
            bool previous =
                backend->alive.load();

            bool current =
                checkBackend(backend);

            backend->alive.store(current);

            if (previous != current)
            {
                if (current)
                {
                    Logger::info(
                        "Backend "
                        + backend->ip
                        + ":"
                        + to_string(backend->port)
                        + " is UP");
                }
                else
                {
                    Logger::warning(
                        "Backend "
                        + backend->ip
                        + ":"
                        + to_string(backend->port)
                        + " is DOWN");
                }
            }
        }

        // 
        for(int i = 0; i < 50 && running.load(); i++)
{
    this_thread::sleep_for(
        chrono::milliseconds(100));
}
    }

    Logger::info(
        "Health checker stopped.");
}