#include "Statistics.h"

#include <iomanip>
#include <iostream>

using namespace std;

Statistics::Statistics(
    vector<shared_ptr<BackendServer>>& backendList)
    :
    backends(backendList)
{
}

void Statistics::clientConnected(
    const shared_ptr<BackendServer>& backend)
{
    if (!backend)
        return;

    backend->activeConnections.fetch_add(1);

    backend->totalRequests.fetch_add(1);
}

void Statistics::clientDisconnected(
    const shared_ptr<BackendServer>& backend)
{
    if (!backend)
        return;

    backend->activeConnections.fetch_sub(1);

if(backend->activeConnections.load() < 0)
{
    backend->activeConnections.store(0);
}
}

void Statistics::printStatistics() const
{
    lock_guard<mutex> lock(statisticsMutex);

    cout << "\n";
    cout << "=============================================================\n";
    cout << "                    BACKEND STATISTICS\n";
    cout << "=============================================================\n";

    cout
        << left
        << setw(18) << "Backend"
        << setw(10) << "Alive"
        << setw(15) << "Active"
        << setw(15) << "Requests"
        << "\n";

    cout << "-------------------------------------------------------------\n";

    for (const auto& backend : backends)
    {
        cout
            << left
            << setw(18)
            << (backend->ip + ":" + to_string(backend->port))

            << setw(10)
            << (backend->alive.load() ? "YES" : "NO")

            << setw(15)
            << backend->activeConnections.load()

            << setw(15)
            << backend->totalRequests.load()

            << "\n";
    }

    cout << "=============================================================\n";
}