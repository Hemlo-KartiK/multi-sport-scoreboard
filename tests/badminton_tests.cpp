#include <catch2/catch_test_macros.hpp>
#include "../include/Badminton.h"

using namespace std;

TEST_CASE("Badminton: initial state", "[badminton]") {
    Badminton b("Team A", "Team B");
    REQUIRE(b.getScore(1) == 0);
    REQUIRE(b.getScore(2) == 0);
    REQUIRE(b.getWinner().empty());
}

TEST_CASE("Badminton: basic scoring for team1", "[badminton]") {
    Badminton b("Team A", "Team B");
    b.updateScore("Team A", 5);
    REQUIRE(b.getScore(1) == 5);
    REQUIRE(b.getScore(2) == 0);
}

TEST_CASE("Badminton: basic scoring for team2", "[badminton]") {
    Badminton b("Team A", "Team B");
    b.updateScore("Team B", 7);
    REQUIRE(b.getScore(1) == 0);
    REQUIRE(b.getScore(2) == 7);
}

TEST_CASE("Badminton: win condition - team1 reaches 21 with 2-point lead", "[badminton]") {
    Badminton b("Team A", "Team B");
    // Team A scores 21, Team B scores 19 (2-point lead)
    for (int i = 0; i < 21; i++) b.updateScore("Team A", 1);
    for (int i = 0; i < 19; i++) b.updateScore("Team B", 1);
    REQUIRE(b.getWinner() == "Team A");
}

TEST_CASE("Badminton: win condition - team2 reaches 21 with 2-point lead", "[badminton]") {
    Badminton b("Team A", "Team B");
    // Team B scores 21, Team A scores 19 (2-point lead)
    for (int i = 0; i < 21; i++) b.updateScore("Team B", 1);
    for (int i = 0; i < 19; i++) b.updateScore("Team A", 1);
    REQUIRE(b.getWinner() == "Team B");
}

TEST_CASE("Badminton: win-by-two after deuce (20-20)", "[badminton]") {
    Badminton b("Team A", "Team B");
    // Both teams reach 20 - deuce
    for (int i = 0; i < 20; i++) b.updateScore("Team A", 1);
    for (int i = 0; i < 20; i++) b.updateScore("Team B", 1);
    // Now team A scores 1 more to make 21-20, but needs 2-point lead
    // So team A needs another point to win at 22-20
    b.updateScore("Team A", 1); // 21-20
    REQUIRE(b.getWinner().empty()); // No winner yet - need 2-point lead
    // Team A scores again to make it 22-20
    b.updateScore("Team A", 1); // 22-20
    REQUIRE(b.getWinner() == "Team A");
}

TEST_CASE("Badminton: 30-point hard cap", "[badminton]") {
    Badminton b("Team A", "Team B");
    // Team A reaches 30 points - should trigger hard cap win
    for (int i = 0; i < 30; i++) b.updateScore("Team A", 1);
    // Team B may have fewer points
    REQUIRE(b.getWinner() == "Team A");
}

TEST_CASE("Badminton: team B 30-point hard cap", "[badminton]") {
    Badminton b("Team A", "Team B");
    // Team B reaches 30 points first
    for (int i = 0; i < 30; i++) b.updateScore("Team B", 1);
    REQUIRE(b.getWinner() == "Team B");
}

TEST_CASE("Badminton: scoring after game completion is ignored", "[badminton]") {
    Badminton b("Team A", "Team B");
    // Finish the game
    for (int i = 0; i < 21; i++) b.updateScore("Team A", 1);
    for (int i = 0; i < 19; i++) b.updateScore("Team B", 1);
    REQUIRE(b.getWinner() == "Team A");

    // Now try scoring after game over - should be ignored
    int beforeScore1 = b.getScore(1);
    b.updateScore("Team A", 100); // Should be ignored
    REQUIRE(b.getScore(1) == beforeScore1); // Score unchanged
}

TEST_CASE("Badminton: deuce at 20-20 with win-by-two eventual", "[badminton]") {
    Badminton b("Team A", "Team B");
    // Reach 20-20
    for (int i = 0; i < 20; i++) {
        b.updateScore("Team A", 1);
        b.updateScore("Team B", 1);
    }
    // Alternate points until someone leads by 2
    b.updateScore("Team A", 1); // 21-20
    REQUIRE(b.getWinner().empty()); // Leads by 1, not 2
    b.updateScore("Team B", 1); // 21-21 - back to deuce
    REQUIRE(b.getWinner().empty());
    b.updateScore("Team A", 1); // 22-21
    REQUIRE(b.getWinner().empty()); // Leads by 1, not 2
    b.updateScore("Team B", 1); // 22-22 - back to deuce
    REQUIRE(b.getWinner().empty());
    b.updateScore("Team A", 1); // 23-22
    REQUIRE(b.getWinner().empty()); // Leads by 1, not 2
    b.updateScore("Team B", 1); // 23-23 - back to deuce
    REQUIRE(b.getWinner().empty());
    b.updateScore("Team A", 1); // 24-23 - leads by 1
    REQUIRE(b.getWinner().empty());
    b.updateScore("Team A", 1); // 25-23 - leads by 2, Team A wins
    REQUIRE(b.getWinner() == "Team A");
}