# TCP Load Balancer

A multithreaded TCP Load Balancer written in Modern C++17.

---

## Features

- Multi-threaded Load Balancer
- Multiple Backend Servers
- Round Robin Scheduling
- Least Connections Scheduling
- Automatic Health Checking
- Automatic Backend Recovery
- Thread-safe Logger
- Runtime Statistics
- Configuration File Support
- Graceful Shutdown
- Modular OOP Design
- CMake Build System

---

## Architecture

```

                 +----------------+
                 |     Client     |
                 +--------+-------+
                          |
                          |
                          v
                +--------------------+
                |   Load Balancer    |
                +---------+----------+
                          |
         +----------------+----------------+
         |                |                |
         |                |                |
         v                v                v
  Scheduler        Statistics      Health Checker
         |
         |
         v
     Backend Servers

```

---

## Scheduling Algorithms

### Round Robin

Requests are distributed equally.

```

Client 1 → Backend 1

Client 2 → Backend 2

Client 3 → Backend 3

Client 4 → Backend 1

```

---

### Least Connections

The request is forwarded to the backend having the fewest active clients.

---

## Health Checking

Every 5 seconds:

- Try TCP connect
- Backend UP → Available
- Backend DOWN → Removed from scheduling
- Recovery happens automatically

---

## Project Structure

```

include/

Backend.h

BackendServer.h

Config.h

HealthChecker.h

LoadBalancer.h

Logger.h

Scheduler.h

SocketUtils.h

Statistics.h

src/

Backend.cpp

Config.cpp

HealthChecker.cpp

LoadBalancer.cpp

Logger.cpp

Scheduler.cpp

SocketUtils.cpp

Statistics.cpp

backend_main.cpp

client_main.cpp

load_balancer_main.cpp

config.txt

CMakeLists.txt

README.md

```

---

## Build

```bash
mkdir build

cd build

cmake ..

make
```

---

## Run

### Terminal 1

```bash
./backend 9001 Backend1
```

### Terminal 2

```bash
./backend 9002 Backend2
```

### Terminal 3

```bash
./backend 9003 Backend3
```

### Terminal 4

```bash
./load_balancer
```

### Terminal 5

```bash
./client
```

---

## Future Improvements

- Thread Pool
- epoll Support
- HTTP Parsing
- Weighted Round Robin
- Response Time Scheduling
- Web Dashboard
- Prometheus Metrics

---

## Technologies

- C++17
- POSIX Sockets
- CMake
- Multithreading
- TCP/IP
- Linux

---

## License

MIT License
