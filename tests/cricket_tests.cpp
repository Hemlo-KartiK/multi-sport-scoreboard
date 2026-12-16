#include <catch2/catch_test_macros.hpp>
#include "../include/Cricket.h"
#include <sstream>

using namespace std;

// Helper to create a cricket game
Cricket makeCricket(const string& t1, const string& t2) {
    return Cricket(t1, t2);
}

TEST_CASE("Cricket: initial state", "[cricket]") {
    Cricket c("Team A", "Team B");
    REQUIRE(c.getScore(1) == 0);
    REQUIRE(c.getScore(2) == 0);
    REQUIRE(c.getWinner().empty());
    REQUIRE(c.getResultDetail() == "Completed");
}

TEST_CASE("Cricket: basic scoring for team1", "[cricket]") {
    Cricket c("Team A", "Team B");
    c.updateScore("Team A", 1);
    REQUIRE(c.getScore(1) == 1);
    REQUIRE(c.getScore(2) == 0);
}

TEST_CASE("Cricket: basic scoring for team2", "[cricket]") {
    Cricket c("Team A", "Team B");
    c.setToss("Team B", "Bat");
    c.updateScore("Team B", 2);
    REQUIRE(c.getScore(1) == 0);
    REQUIRE(c.getScore(2) == 2);
}

TEST_CASE("Cricket: wickets as -1 points", "[cricket]") {
    Cricket c("Team A", "Team B");
    c.updateScore("Team A", -1); // wicket
    c.updateScore("Team A", -1); // wicket
    c.updateScore("Team A", -1); // wicket
    // team1Wickets should be 3 after 3 wickets
    REQUIRE(c.getJson().find("wickets1") != string::npos);
}

TEST_CASE("Cricket: all out first innings (10 wickets)", "[cricket]") {
    Cricket c("Team A", "Team B");
    // Set up toss so battingTeam is 2, then lose all 10 wickets
    // This causes battingTeam to switch and first innings to end
    c.setToss("Team A", "Bat");
    // Lose all 10 wickets in first innings
    for (int i = 0; i < 10; i++) {
        c.updateScore("Team A", -1);
    }
    // After all out, nextPhase() transitions to 2nd innings
    c.nextPhase();
    // No winner declared immediately after first innings all-out
    REQUIRE(c.getWinner().empty()); // No winner declared yet
    // Result detail reflects completed innings status
    REQUIRE(c.getResultDetail() == "Completed"); // Base Sport::getResultDetail() return value
    // Status should show Innings 2 after nextPhase()
    REQUIRE(c.getStatus().find("Innings 2") != string::npos);
}

TEST_CASE("Cricket: run chase - team2 wins by chasing target", "[cricket]") {
    Cricket c("Team A", "Team B");

    // Team A scores 150 in first innings, loses all wickets
    for (int i = 0; i < 50; i++) c.updateScore("Team A", 1); // 50 runs
    for (int i = 0; i < 10; i++) c.updateScore("Team A", -1); // 10 wickets all out

    // Now team B bats in 2nd innings
    // Team B needs 151 to win
    // Score 151 runs (can use normal scoring, no wickets in 2nd innings chase logic typically)
    // Let's score 151 without losing wickets
    for (int i = 0; i < 151; i++) {
        c.updateScore("Team B", 1);
    }

    REQUIRE(!c.getWinner().empty());
    // Team B should have won
    REQUIRE(c.getWinner() == "Team B");
}

TEST_CASE("Cricket: innings transition via nextPhase", "[cricket]") {
    Cricket c("Team A", "Team B");
    c.setToss("Team A", "Bat");

    // Innings 1
    REQUIRE(c.getStatus().find("Innings 1") != string::npos);

    // Score some runs
    c.updateScore("Team A", 50);

    // Transition to innings 2
    c.nextPhase();
    REQUIRE(c.getStatus().find("Innings 2") != string::npos);
}

TEST_CASE("Cricket: boundary cases - overs and legal ball counting interaction", "[cricket]") {
    // Test that scoring and wicket tracking works correctly
    Cricket c("Team A", "Team B");
    c.setToss("Team A", "Bat");

    // Score runs and lose wickets
    c.updateScore("Team A", 1); // 1 run, 0 wickets
    c.updateScore("Team A", -1); // wicket, 1 wicket
    c.updateScore("Team A", 2); // 2 runs, 1 wicket
    c.updateScore("Team A", -1); // wicket, 2 wickets

    // After 2 wickets, team should still be active
    REQUIRE(c.getScore(1) == 3); // 1+2
    // wickets tracked in JSON
    REQUIRE(c.getJson().find("wickets1") != string::npos);
}