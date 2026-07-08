# 🚀 TCP Load Balancer (C++17)

A high-performance multithreaded TCP Load Balancer built from scratch in Modern C++17 using POSIX sockets.

The project simulates how production load balancers distribute incoming TCP connections across multiple backend servers while providing health monitoring, automatic failover, and multiple scheduling algorithms.

---

## ✨ Features

- ✅ Multi-threaded TCP Load Balancer
- ✅ Round Robin Scheduling
- ✅ Least Connections Scheduling
- ✅ Automatic Backend Health Checking
- ✅ Automatic Backend Recovery
- ✅ Thread-safe Logging
- ✅ Runtime Statistics
- ✅ Configurable Backend Servers
- ✅ Graceful Shutdown
- ✅ Modern C++17
- ✅ CMake Build System

---

## 🏗 Architecture

```
                 Client
                    │
                    ▼
          +------------------+
          |  Load Balancer   |
          +--------+---------+
                   │
        +----------+-----------+
        │          │           │
        ▼          ▼           ▼
  Scheduler   Statistics   Health Checker
        │
        ▼
+-------+-------+-------+
| Backend1 | Backend2 | Backend3 |
+----------+----------+----------+
```

---

## ⚙ Scheduling Algorithms

### Round Robin

```
Request 1 → Backend 1
Request 2 → Backend 2
Request 3 → Backend 3
Request 4 → Backend 1
```

---

### Least Connections

Each request is routed to the backend with the fewest active client connections.

---

## ❤️ Health Checking

Every 5 seconds the load balancer:

- Attempts a TCP connection to each backend
- Marks unreachable servers as **DOWN**
- Removes unhealthy servers from scheduling
- Automatically restores them when they become available again

---

## 📁 Project Structure

```
include/
src/
config.txt
CMakeLists.txt
README.md
```

---

## 🛠 Build

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

---

## ▶ Running

### Backend Servers

```bash
./backend 9001 Backend1
./backend 9002 Backend2
./backend 9003 Backend3
```

### Load Balancer

```bash
./load_balancer
```

### Client

```bash
./client
```

---

## 🧪 Example

```
Message:
Hello

Response:
[Backend2] Hello
```

Subsequent requests are distributed according to the selected scheduling algorithm.

---
Backend1
Backend2
Backend3

↓

Client sends request

↓

Load Balancer

↓

Backend2 replies

↓

Health Checker marks Backend2 DOWN

↓

Traffic automatically shifts to Backend1 & Backend3

## 🧰 Tech Stack

- C++17
- POSIX Sockets
- Multithreading (`std::thread`)
- CMake
- Linux / WSL

---

## 🚀 Future Improvements

- Thread Pool
- epoll-based Event Loop
- HTTP Load Balancer
- Weighted Round Robin
- Response-Time Scheduling
- Metrics Dashboard
- Prometheus Integration

---

## 📜 License

MIT
