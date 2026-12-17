#include <catch2/catch_test_macros.hpp>
#include "../include/Football.h"

using namespace std;

TEST_CASE("Football: sport name") {
    Football f("Team A", "Team B");
    REQUIRE(f.getName() == "Football");
}

TEST_CASE("Football: initial state") {
    Football f("Team A", "Team B");
    REQUIRE(f.getScore(1) == 0);
    REQUIRE(f.getScore(2) == 0);
    REQUIRE(f.getWinner().empty());
}

TEST_CASE("Football: team1 scoring") {
    Football f("Team A", "Team B");
    f.updateScore("Team A", 1);
    REQUIRE(f.getScore(1) == 1);
}

TEST_CASE("Football: team2 scoring") {
    Football f("Team A", "Team B");
    f.updateScore("Team B", 1);
    REQUIRE(f.getScore(2) == 1);
}

TEST_CASE("Football: win condition - team1 reaches 5 goals") {
    Football f("Team A", "Team B");
    // Team A scores 5 goals
    for (int i = 0; i < 5; i++) f.updateScore("Team A", 1);
    REQUIRE(f.getWinner() == "Team A");
}

TEST_CASE("Football: win condition - team2 reaches 5 goals") {
    Football f("Team A", "Team B");
    // Team B scores 5 goals
    for (int i = 0; i < 5; i++) f.updateScore("Team B", 1);
    REQUIRE(f.getWinner() == "Team B");
}

TEST_CASE("Football: scoring after game completion is ignored") {
    Football f("Team A", "Team B");
    // Finish the game - Team A wins with 5 goals
    for (int i = 0; i < 5; i++) f.updateScore("Team A", 1);
    REQUIRE(f.getWinner() == "Team A");

    // Scoring after game should be ignored
    int beforeScore1 = f.getScore(1);
    f.updateScore("Team A", 999);
    REQUIRE(f.getScore(1) == beforeScore1);
}

TEST_CASE("Football: boundary - exactly 5 goals wins") {
    Football f("Team A", "Team B");
    // Team A scores exactly 5 goals
    for (int i = 0; i < 5; i++) f.updateScore("Team A", 1);
    REQUIRE(f.getWinner() == "Team A");
}

TEST_CASE("Football: scoring beyond 5 in single update") {
    Football f("Team A", "Team B");
    // Team A scores 6 goals in one update (implementation uses >= 5)
    f.updateScore("Team A", 6);
    REQUIRE(f.getWinner() == "Team A");
}

TEST_CASE("Football: getJson representation") {
    Football f("Team A", "Team B");
    f.updateScore("Team A", 2);
    f.updateScore("Team B", 1);

    string json = f.getJson();

    REQUIRE(json.find("Football") != string::npos);
    REQUIRE(json.find("Team A") != string::npos);
    REQUIRE(json.find("Team B") != string::npos);
    REQUIRE(json.find("2") != string::npos); // score1
    REQUIRE(json.find("1") != string::npos); // score2
    REQUIRE(json.find("Team A") != string::npos); // winner (Team A has 2 goals, but no winner yet since < 5)
    REQUIRE(json.find("abandoned") != string::npos);
}