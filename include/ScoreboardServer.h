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
#include <stack>
#include <mutex>

using namespace std;

class ScoreboardServer {
    httplib::Server svr;
    unique_ptr<Sport> currentSport;
    stack<unique_ptr<Sport>> undoStack;
    stack<unique_ptr<Sport>> redoStack;
    mutex matchMutex;
    // Absolute path to the public/ directory, resolved relative to the executable.
    string publicDir;
public:
    ScoreboardServer();
    void start();

private:
    void setupRoutes();
    string getParam(const string& body, const string& key);
    void sendError(httplib::Response& res, int status, const std::string& message);
    void recordAction(unique_ptr<Sport> previous);
    bool undoLastAction();
    bool redoLastAction();
    void clearHistory();
    string getStateJson() const;
};

#endif
