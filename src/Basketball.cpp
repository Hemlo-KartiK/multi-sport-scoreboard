#include "Basketball.h"
#include <sstream>

string Basketball::getName() const { return "Basketball"; }

void Basketball::updateScore(string team, int points) {
    if (!winnerName.empty()) return;

    if (team == team1Name) {
        team1Score += points;
    } else {
        team2Score += points;
    }

    // Win condition: First to 21 wins
    if (team1Score >= 21) {
        winnerName = team1Name;
    } else if (team2Score >= 21) {
        winnerName = team2Name;
    }
}

string Basketball::getJson() const {
    stringstream ss;
    ss << "{";
    ss << "\"sport\": \"Basketball\",";
    ss << "\"team1\": \"" << team1Name << "\",";
    ss << "\"team2\": \"" << team2Name << "\",";
    ss << "\"score1\": " << team1Score << ",";
    ss << "\"score2\": " << team2Score << ",";
    ss << "\"winner\": \"" << winnerName << "\",";
    ss << "\"abandoned\": " << (abandoned ? "true" : "false");
    ss << "}";
    return ss.str();
}
unique_ptr<Sport> Basketball::clone() const {
    return make_unique<Basketball>(*this);
}
