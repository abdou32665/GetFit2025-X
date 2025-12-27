#include "SystemLogger.h"
#pragma warning(disable : 4996)

void SystemLogger::LogEvent(string user, string action) {
    ofstream file("system_logs.txt", ios::app);
    if (file.is_open()) {
        file << "[" << GetCurrentTime() << "] " << user << " >> " << action << "\n";
        file.close();
    }
}

vector<string> SystemLogger::GetRecentLogs() {
    vector<string> lines;
    ifstream file("system_logs.txt");
    string line;
    if (file.is_open()) {
        while (getline(file, line)) lines.push_back(line);
        file.close();
    }
    if (lines.size() > 50) return vector<string>(lines.end() - 50, lines.end());
    return lines;
}

string SystemLogger::GetCurrentTime() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    char buffer[80];
    strftime(buffer, 80, "%Y-%m-%d %H:%M:%S", ltm);
    return string(buffer);
}