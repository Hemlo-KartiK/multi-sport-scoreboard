cmake_minimum_required(VERSION 3.14)
project(multi_sport_scoreboard CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(scoreboard
    src/main.cpp
    src/ArchiveManager.cpp
    src/Badminton.cpp
    src/Basketball.cpp
    src/Cricket.cpp
    src/Football.cpp
    src/ScoreboardServer.cpp
    src/Sport.cpp
)

target_include_directories(scoreboard PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/third_party
)

if(WIN32)
    target_compile_definitions(scoreboard PRIVATE _WIN32_WINNT=0x0A00)
    target_link_libraries(scoreboard PRIVATE ws2_32)
else()
    find_package(Threads REQUIRED)
    target_link_libraries(scoreboard PRIVATE Threads::Threads)
endif()

add_custom_command(TARGET scoreboard POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_SOURCE_DIR}/public"
    "$<TARGET_FILE_DIR:scoreboard>/public"
)
