#include <catch2/catch_test_macros.hpp>
#include "../include/Basketball.h"

using namespace std;

TEST_CASE("Basketball: initial state", "[basketball]") {
    Basketball b("Team A", "Team B");
    REQUIRE(b.getScore(1) == 0);
    REQUIRE(b.getScore(2) == 0);
    REQUIRE(b.getWinner().empty());
}

TEST_CASE("Basketball: one-point scoring", "[basketball]") {
    Basketball b("Team A", "Team B");
    b.updateScore("Team A", 1);
    REQUIRE(b.getScore(1) == 1);
}

TEST_CASE("Basketball: two-point scoring", "[basketball]") {
    Basketball b("Team A", "Team B");
    b.updateScore("Team A", 2);
    REQUIRE(b.getScore(1) == 2);
}

TEST_CASE("Basketball: three-point scoring", "[basketball]") {
    Basketball b("Team A", "Team B");
    b.updateScore("Team A", 3);
    REQUIRE(b.getScore(1) == 3);
}

TEST_CASE("Basketball: mixed scoring events", "[basketball]") {
    Basketball b("Team A", "Team B");
    b.updateScore("Team A", 3); // 3-pointer
    b.updateScore("Team A", 2); // 2-pointer
    b.updateScore("Team A", 1); // 1-pointer (free throw)
    REQUIRE(b.getScore(1) == 6);
}

TEST_CASE("Basketball: win condition - team1 reaches 21", "[basketball]") {
    Basketball b("Team A", "Team B");
    // Score 21 points for Team A
    for (int i = 0; i < 21; i++) b.updateScore("Team A", 1);
    REQUIRE(b.getWinner() == "Team A");
}

TEST_CASE("Basketball: win condition - team2 reaches 21", "[basketball]") {
    Basketball b("Team A", "Team B");
    // Score 21 points for Team B
    for (int i = 0; i < 21; i++) b.updateScore("Team B", 1);
    REQUIRE(b.getWinner() == "Team B");
}

TEST_CASE("Basketball: win after 21 - scoring ignored", "[basketball]") {
    Basketball b("Team A", "Team B");
    // Score 21 for Team A
    for (int i = 0; i < 21; i++) b.updateScore("Team A", 1);
    REQUIRE(b.getWinner() == "Team A");

    // Scoring after game should be ignored
    int beforeScore1 = b.getScore(1);
    b.updateScore("Team A", 999);
    REQUIRE(b.getScore(1) == beforeScore1);
}