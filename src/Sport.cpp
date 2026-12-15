#include "Sport.h"

Sport::Sport(string t1, string t2) : team1Name(t1), team2Name(t2), team1Score(0), team2Score(0), winnerName(""), abandoned(false), archived(false) {}

// For console debugging
void Sport::displayScore() const {
    cout << team1Name << ": " << team1Score << " - " << team2Name << ": " << team2Score << endl;
}
