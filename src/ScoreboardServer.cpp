#include "ScoreboardServer.h"
#include <fstream>
#include <iostream>
#include <filesystem>
#include <vector>
#include <stdexcept>
#include <utility>

#if defined(_WIN32)
    #include <windows.h>
    #include <direct.h>
    #define PLATFORM_CHDIR _chdir
    #define PATH_SEP '\\'
#elif defined(__APPLE__)
    #include <unistd.h>
    #include <mach-o/dyld.h>
    #define PLATFORM_CHDIR chdir
    #define PATH_SEP '/'
#else
    #include <unistd.h>
    #define PLATFORM_CHDIR chdir
    #define PATH_SEP '/'
#endif

ScoreboardServer::ScoreboardServer() : currentSport(nullptr) {
    // Resolve the public/ directory relative to the executable's location so
    // static assets are found no matter which directory the server is
    // launched from. The executable sits next to the public/ directory in the
    // repository layout (main.exe / main at the root, public/ as its sibling).

    string executablePath;

    #if defined(_WIN32)
        vector<char> exePath(32768);
        DWORD length = GetModuleFileNameA(nullptr, exePath.data(), static_cast<DWORD>(exePath.size()));

        if (length == 0 || length >= exePath.size()) {
            throw runtime_error("Unable to determine executable path.");
        }

        executablePath = string(exePath.data(), length);

    #elif defined(__APPLE__)
        uint32_t size = 0;
        _NSGetExecutablePath(nullptr, &size);

        vector<char> exePath(size);

        if (_NSGetExecutablePath(exePath.data(), &size) != 0) {
            throw runtime_error("Unable to determine executable path.");
        }

        executablePath = string(exePath.data());

    #else
        vector<char> exePath(4096);
        ssize_t length = readlink("/proc/self/exe", exePath.data(), exePath.size());

        if (length <= 0 || static_cast<size_t>(length) >= exePath.size()) {
            throw runtime_error("Unable to determine executable path.");
        }

        executablePath = string(exePath.data(), length);
    #endif

    filesystem::path executableDir = filesystem::absolute(executablePath).parent_path();

    publicDir = (executableDir / "public").lexically_normal().string();

    // Change to the executable's directory so relative data files such as
    // scores.csv continue to work regardless of the launch directory.
    PLATFORM_CHDIR(executableDir.string().c_str());

    setupRoutes();
}

void ScoreboardServer::start() {
    cout << "Server started at http://localhost:8080" << endl;
    svr.listen("0.0.0.0", 8080);
}

void ScoreboardServer::setupRoutes() {
    // Serve static files
    svr.set_mount_point("/", publicDir);

    // Serve index.html as root
    svr.Get("/", [this](const httplib::Request&, httplib::Response& res) {
        string indexPath = publicDir;
        indexPath += PATH_SEP;
        indexPath += "index.html";
        ifstream file(indexPath);
        if (file) {
            stringstream buffer;
            buffer << file.rdbuf();
            res.set_content(buffer.str(), "text/html");
        } else {
            res.set_content("<h1>Scoreboard Frontend Not Found</h1>", "text/html");
        }
    });

    svr.Get("/scores", [this](const httplib::Request&, httplib::Response& res) {
        lock_guard<mutex> lock(matchMutex);
        if (currentSport) {
            res.set_content(getStateJson(), "application/json");
        } else {
            res.set_content("{}", "application/json");
        }
    });

    svr.Get("/abandon", [this](const httplib::Request&, httplib::Response& res) {
        lock_guard<mutex> lock(matchMutex);
        if (currentSport && !currentSport->isAbandoned() && currentSport->getWinner().empty()) {
            currentSport->abandon();
            if (!currentSport->isArchived()) {
                ArchiveManager::writeCSV(
                    currentSport->getName(),
                    currentSport->getTeamName(1), currentSport->getScore(1),
                    currentSport->getTeamName(2), currentSport->getScore(2),
                    "Abandoned"
                );
                currentSport->setArchived();
            }
            res.set_content("{\"status\":\"abandoned\"}", "application/json");
        } else {
            res.set_content("{\"status\":\"error\", \"message\":\"No active game or already ended\"}", "application/json");
        }
    });

    svr.Get("/history", [this](const httplib::Request&, httplib::Response& res) {
        lock_guard<mutex> lock(matchMutex);
        res.set_content(ArchiveManager::readHistory(), "application/json");
    });

    svr.Post("/start", [this](const httplib::Request& req, httplib::Response& res) {
        lock_guard<mutex> lock(matchMutex);
        // Using query parameters or body parameters via httplib helper
        string sport = req.get_param_value("sport");
        string t1 = req.get_param_value("team1");
        string t2 = req.get_param_value("team2");
        string tossWin = req.get_param_value("tossWin");
        string choice = req.get_param_value("choice");

        if (currentSport) {
            // Archive previous game if not already archived
            if (!currentSport->isArchived()) {
                 string result = currentSport->getWinner().empty() ? "Interrupted" : currentSport->getResultDetail();
                 // For Cricket, we might want to store more info, but the CSV format is fixed.
                 // The 6th column is 'remark'. "Completed" was there. Now we put resultDetail.
                 ArchiveManager::writeCSV(
                     currentSport->getName(),
                     currentSport->getTeamName(1), currentSport->getScore(1),
                     currentSport->getTeamName(2), currentSport->getScore(2),
                     result
                 );
                 currentSport->setArchived();
            }
        }

        if (sport == "Cricket") {
            auto c = make_unique<Cricket>(t1, t2);
            c->setToss(tossWin, choice);
            currentSport = move(c);
        }
        else if (sport == "Football") currentSport = make_unique<Football>(t1, t2);
        else if (sport == "Basketball") currentSport = make_unique<Basketball>(t1, t2);
        else if (sport == "Badminton") currentSport = make_unique<Badminton>(t1, t2);
        else {
            res.status = 400;
            res.set_content("Invalid Sport", "text/plain");
            return;
        }
        clearHistory();
        res.set_content("Game Started", "text/plain");
    });

    // Endpoint for Finish Innings (Next Phase)
    svr.Post("/nextphase", [this](const httplib::Request&, httplib::Response& res) {
        lock_guard<mutex> lock(matchMutex);
        if (currentSport && currentSport->getName() == "Cricket" && currentSport->getWinner().empty() && !currentSport->isAbandoned()) {
            // We assume Cricket because only Cricket uses phases currently
            // Ideally use dynamic_cast but unique_ptr<Sport> needs RTTI and we have it.
            // But let's just create nextPhase in base class
            string status = currentSport->getStatus(); // Check if innings 1
            auto previous = currentSport->clone();

            currentSport->nextPhase();

            if (previous->getJson() != currentSport->getJson()) {
                    recordAction(move(previous));
            }
            res.set_content("{\"status\":\"ok\"}", "application/json");
        } else {
            res.set_content("{\"status\":\"error\"}", "application/json");
        }
    });

   svr.Post("/update", [this](const httplib::Request& req, httplib::Response& res) {
        lock_guard<mutex> lock(matchMutex);
        if (!currentSport) {
            res.status = 400;
            res.set_content("No active game", "text/plain");
            return;
        }
        if (currentSport->isArchived() || currentSport->isAbandoned()) {
            res.status = 409;
            res.set_content("Match already finalized", "text/plain");
            return;
        }
        string team = req.get_param_value("team");
        string pts = req.get_param_value("points");
        try {
            int points = stoi(pts);

            // Preserve the current state
            auto previous = currentSport->clone();

            // Perform the scoring operation
            currentSport->updateScore(team, points);

            // Save history only if the state changed
            if (previous->getJson() != currentSport->getJson()) {
                recordAction(move(previous));
            }

            // Real-time archiving if game ends
            if (!currentSport->getWinner().empty() && !currentSport->isArchived()) {
                ArchiveManager::writeCSV(
                    currentSport->getName(),
                    currentSport->getTeamName(1), currentSport->getScore(1),
                    currentSport->getTeamName(2), currentSport->getScore(2),
                    "Completed"
                );
                currentSport->setArchived();
            }

            res.set_content(getStateJson(), "application/json");
        } catch (...) {
            res.status = 400;
            res.set_content("Invalid Input", "text/plain");
        }
    });

    svr.Post("/undo", [this](const httplib::Request&, httplib::Response& res) {
        lock_guard<mutex> lock(matchMutex);

        if (!currentSport ||
            currentSport->isArchived() ||
            currentSport->isAbandoned() ||
            !undoLastAction()) {

            res.status = 409;
            res.set_content("{\"error\":\"Cannot undo\"}", "application/json");
            return;
        }

        res.set_content(getStateJson(), "application/json");
    });

    svr.Post("/redo", [this](const httplib::Request&, httplib::Response& res) {
        lock_guard<mutex> lock(matchMutex);

        if (!currentSport ||
            currentSport->isArchived() ||
            currentSport->isAbandoned() ||
            !redoLastAction()) {

            res.status = 409;
            res.set_content("{\"error\":\"Cannot redo\"}", "application/json");
            return;
        }

        res.set_content(getStateJson(), "application/json");
    });
}

string ScoreboardServer::getParam(const string& body, const string& key) {
    // Very basic parsing for url-encoded or JSON body
    // Assuming url-encoded: key=value&key2=value2
    size_t pos = body.find(key + "=");
    if (pos == string::npos) return "";
    pos += key.length() + 1;
    size_t end = body.find("&", pos);
    if (end == string::npos) end = body.length();
    string val = body.substr(pos, end - pos);
    // Decode URL encoding if necessary (simplified: replace + with space)
    for (auto& c : val) if(c == '+') c = ' ';
    return val;
}
void ScoreboardServer::recordAction(unique_ptr<Sport> previous) {
    undoStack.push(move(previous));
    while (!redoStack.empty()) {
        redoStack.pop();
    }
}

bool ScoreboardServer::undoLastAction() {
    if (!currentSport || undoStack.empty()) {
        return false;
    }
    redoStack.push(move(currentSport));
    currentSport = move(undoStack.top());
    undoStack.pop();
    return true;
}

bool ScoreboardServer::redoLastAction() {
    if (!currentSport || redoStack.empty()) {
        return false;
    }
    undoStack.push(move(currentSport));
    currentSport = move(redoStack.top());
    redoStack.pop();
    return true;
}

void ScoreboardServer::clearHistory() {
    while (!undoStack.empty()) {
        undoStack.pop();
    }
    while (!redoStack.empty()) {
        redoStack.pop();
    }
}
string ScoreboardServer::getStateJson() const {
    if (!currentSport) {
        return "{}";
    }

    string json = currentSport->getJson();

    bool active = !currentSport->isArchived()
               && !currentSport->isAbandoned();

    bool canUndo = active && !undoStack.empty();
    bool canRedo = active && !redoStack.empty();

    json.pop_back(); // Remove closing bracket }

    json += ",\"canUndo\":";
    json += canUndo ? "true" : "false";

    json += ",\"canRedo\":";
    json += canRedo ? "true" : "false";

    json += "}";

    return json;
}
