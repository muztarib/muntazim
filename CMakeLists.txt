cmake_minimum_required(VERSION 3.16)
project(Scheduler)

set(CMAKE_CXX_STANDARD 20)

set(SOURCES
        main.cpp
        process.cpp
        parser.cpp
        scheduler.cpp
        system.cpp
        logger.cpp
        metrics.cpp
        utils.cpp
)

add_executable(Scheduler ${SOURCES})
