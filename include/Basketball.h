#ifndef BASKETBALL_H
#define BASKETBALL_H

#include "Sport.h"
#include <string>

class Basketball : public Sport {
public:
    Basketball(string t1, string t2) : Sport(t1, t2) {}
    unique_ptr<Sport> clone() const override;
    string getName() const override;
    void updateScore(string team, int points) override;
    string getJson() const override;
};

#endif
