#include "Badminton.h"
#include <sstream>

string Badminton::getName() const { return "Badminton"; }

void Badminton::updateScore(string team, int points) {
    if (!winnerName.empty()) return; // Game already over

    if (team == team1Name) {
        team1Score += points;
    } else {
        team2Score += points;
    }

    // Check for win condition: 21 points and lead by 2
    if (team1Score >= 21) {
        if (team1Score >= team2Score + 2) winnerName = team1Name;
        else if (team1Score == 30) winnerName = team1Name; // Max points cap
    } else if (team2Score >= 21) {
        if (team2Score >= team1Score + 2) winnerName = team2Name;
        else if (team2Score == 30) winnerName = team2Name;
    }
}

string Badminton::getJson() const {
    stringstream ss;
    ss << "{";
    ss << "\"sport\": \"Badminton\",";
    ss << "\"team1\": \"" << team1Name << "\",";
    ss << "\"team2\": \"" << team2Name << "\",";
    ss << "\"score1\": " << team1Score << ",";
    ss << "\"score2\": " << team2Score << ",";
    ss << "\"winner\": \"" << winnerName << "\",";
    ss << "\"abandoned\": " << (abandoned ? "true" : "false");
    ss << "}";
    return ss.str();
}
unique_ptr<Sport> Badminton::clone() const {
    return make_unique<Badminton>(*this);
}