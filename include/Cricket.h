#ifndef CRICKET_H
#define CRICKET_H

#include "Sport.h"
#include <string>

class Cricket : public Sport {
    int team1Wickets;
    int team2Wickets;
    int battingTeam; // 1 or 2
    int currentInnings; // 1 or 2
    string tossWinner;
    string tossChoice;
    string resultDetail;

public:
    Cricket(string t1, string t2);
    unique_ptr<Sport> clone() const override;

    // Configure toss and initial batting team
    void setToss(string winner, string choice);
    string getName() const override;
    void nextPhase() override;
    string getStatus() const override;
    string getResultDetail() const override;
    void updateScore(string team, int points) override;
    string getJson() const override;
};

#endif
