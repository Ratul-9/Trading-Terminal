cmake_minimum_required(VERSION 3.16)

project(Trading_Terminal LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ---- Find ZeroMQ ----
find_package(PkgConfig REQUIRED)
pkg_check_modules(ZMQ REQUIRED libzmq)

# ---- Include directories ----
include_directories(
    ${ZMQ_INCLUDE_DIRS}
    include
)

# ---- Source files ----
add_executable(Sim
    src/main.cpp
    src/engine/chart_service.cpp
    src/engine/distributor_service.cpp
)

# ---- Link libraries ----
target_link_libraries(Sim
    ${ZMQ_LIBRARIES}
    pthread
)
