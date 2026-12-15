#ifndef ARCHIVEMANAGER_H
#define ARCHIVEMANAGER_H

#include <string>
#include <vector>

using namespace std;

class ArchiveManager {
public:
    static void writeCSV(const string& sport, const string& team1, int score1, const string& team2, int score2, const string& remark = "");
    static string readHistory();
};

#endif
