cmake_minimum_required(VERSION 3.16)
project(multi_sport_scoreboard CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Main application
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

# Testing with Catch2 and CTest
include(CTest)
include(FetchContent)

if(BUILD_TESTING)
    FetchContent_Declare(
            Catch2
            GIT_REPOSITORY https://github.com/catchorg/Catch2.git
            GIT_TAG v3.8.1
    )

    FetchContent_MakeAvailable(Catch2)

    add_executable(scoreboard_tests
            tests/cricket_tests.cpp
            tests/badminton_tests.cpp
            tests/basketball_tests.cpp
            tests/football_tests.cpp
            tests/archivemanager_tests.cpp
            src/Sport.cpp
            src/Cricket.cpp
            src/Badminton.cpp
            src/Basketball.cpp
            src/Football.cpp
            src/ArchiveManager.cpp
    )

    target_include_directories(scoreboard_tests PRIVATE
            ${CMAKE_SOURCE_DIR}/include
            ${CMAKE_SOURCE_DIR}/third_party
    )

    target_link_libraries(scoreboard_tests PRIVATE
            Catch2::Catch2WithMain
    )

    include(Catch)
    catch_discover_tests(scoreboard_tests)
endif()
