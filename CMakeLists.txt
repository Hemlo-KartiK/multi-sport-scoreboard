cmake_minimum_required(VERSION 3.14)
project(multi_sport_scoreboard CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(scoreboard main.cpp)

if(WIN32)
    target_compile_definitions(scoreboard PRIVATE _WIN32_WINNT=0x0A00)
    target_link_libraries(scoreboard PRIVATE ws2_32)
else()
    find_package(Threads REQUIRED)
    target_link_libraries(scoreboard PRIVATE Threads::Threads)
endif()
