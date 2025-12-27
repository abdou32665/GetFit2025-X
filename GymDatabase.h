#pragma once
#include <string>
#include <vector>
#include "sqlite3.h"

using namespace std;

class GymDatabase {
private:
    sqlite3* db;

public:
    GymDatabase();
    ~GymDatabase();

    void Initialize();

    // Actions
    void AddStudent(int id, string nom);
    void AddTransaction(string type, double amount, string desc, string date);

    // Readers
    vector<string> GetAllStudents();
    vector<string> GetHistory();
};