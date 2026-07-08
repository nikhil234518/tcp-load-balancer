cmake_minimum_required(VERSION 3.10)

project(TCPLoadBalancer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

include_directories(include)

###########################################################
# Load Balancer
###########################################################

add_executable(load_balancer

    src/load_balancer_main.cpp
    src/LoadBalancer.cpp

    src/Config.cpp
    src/Scheduler.cpp
    src/Statistics.cpp
    src/HealthChecker.cpp

    src/Logger.cpp
    src/SocketUtils.cpp
)

target_link_libraries(
    load_balancer
    Threads::Threads
)

###########################################################
# Backend
###########################################################

add_executable(backend

    src/backend_main.cpp
    src/Backend.cpp

    src/Logger.cpp
    src/SocketUtils.cpp
)

target_link_libraries(
    backend
    Threads::Threads
)

###########################################################
# Client
###########################################################

add_executable(client

    src/client_main.cpp

    src/Logger.cpp
    src/SocketUtils.cpp
)

target_link_libraries(
    client
    Threads::Threads
)