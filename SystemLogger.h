#pragma once
#include <string>
#include <fstream>
#include <ctime>
#include <vector>
using namespace std;

class SystemLogger {
public:
    static void LogEvent(string user, string action);
    static vector<string> GetRecentLogs();
private:
    static string GetCurrentTime();
};