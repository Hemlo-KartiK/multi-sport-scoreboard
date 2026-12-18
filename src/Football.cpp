#include "Football.h"
#include <sstream>

string Football::getName() const { return "Football"; }

void Football::updateScore(string team, int points) {
    if (!winnerName.empty()) return;

    if (team == team1Name) {
        team1Score += points;
    } else {
        team2Score += points;
    }

    // Win condition: First to 5 goals
    if (team1Score >= 5) winnerName = team1Name;
    else if (team2Score >= 5) winnerName = team2Name;
}

string Football::getJson() const {
    stringstream ss;
    ss << "{";
    ss << "\"sport\": \"Football\",";
    ss << "\"team1\": \"" << team1Name << "\",";
    ss << "\"team2\": \"" << team2Name << "\",";
    ss << "\"score1\": " << team1Score << ",";
    ss << "\"score2\": " << team2Score << ",";
    ss << "\"winner\": \"" << winnerName << "\",";
    ss << "\"abandoned\": " << (abandoned ? "true" : "false");
    ss << "}";
    return ss.str();
}
unique_ptr<Sport> Football::clone() const {
    return make_unique<Football>(*this);
}