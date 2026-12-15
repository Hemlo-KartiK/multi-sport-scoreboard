#ifndef SCOREBOARDSERVER_H
#define SCOREBOARDSERVER_H

#include "httplib.h"
#include "Sport.h"
#include "Cricket.h"
#include "Football.h"
#include "Basketball.h"
#include "Badminton.h"
#include "ArchiveManager.h"
#include <memory>
#include <map>
#include <sstream>
#include <string>

using namespace std;

class ScoreboardServer {
    httplib::Server svr;
    unique_ptr<Sport> currentSport;

    // Absolute path to the public/ directory, resolved relative to the executable.
    string publicDir;

public:
    ScoreboardServer();
    void start();

private:
    void setupRoutes();
    string getParam(const string& body, const string& key);
};

#endif
