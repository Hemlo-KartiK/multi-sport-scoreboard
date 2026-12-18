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
#include <mutex>

using namespace std;

class ScoreboardServer {
    httplib::Server svr;
    unique_ptr<Sport> currentSport;
    mutable std::mutex stateMutex_;
    // Absolute path to the public/ directory, resolved relative to the executable.
    string publicDir;
public:
    ScoreboardServer();
    void start();

private:
    void setupRoutes();
    string getParam(const string& body, const string& key);
    void sendError(httplib::Response& res, int status, const std::string& message);
};

#endif
