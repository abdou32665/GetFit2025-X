#include "GymDatabase.h"
#include <iostream>
#include <Windows.h> 

// 👇 THIS LINE FIXES YOUR LINKER ERROR (LNK2019)
#pragma comment(lib, "user32.lib")

GymDatabase::GymDatabase() {
    // We use the Public folder to avoid Permission Errors
    const char* path = "C:\\Users\\Public\\GetFitData.db";

    int exit = sqlite3_open(path, &db);

    if (exit != SQLITE_OK) {
        MessageBoxA(NULL, "Erreur critique: Impossible de créer la BDD !", "Erreur SQL", MB_OK | MB_ICONERROR);
    }

    Initialize();
}

GymDatabase::~GymDatabase() {
    sqlite3_close(db);
}

void GymDatabase::Initialize() {
    char* errMsg;

    string sqlStudents = "CREATE TABLE IF NOT EXISTS STUDENTS("
        "ID INT PRIMARY KEY NOT NULL, "
        "NOM TEXT NOT NULL);";

    string sqlFinance = "CREATE TABLE IF NOT EXISTS FINANCE("
        "ID INTEGER PRIMARY KEY AUTOINCREMENT, "
        "TYPE TEXT, AMOUNT REAL, DESC TEXT, DATE TEXT);";

    sqlite3_exec(db, sqlStudents.c_str(), NULL, 0, &errMsg);
    sqlite3_exec(db, sqlFinance.c_str(), NULL, 0, &errMsg);
}

void GymDatabase::AddStudent(int id, string nom) {
    string sql = "INSERT OR REPLACE INTO STUDENTS (ID, NOM) VALUES (" + to_string(id) + ", '" + nom + "');";
    sqlite3_exec(db, sql.c_str(), NULL, 0, NULL);
}

void GymDatabase::AddTransaction(string type, double amount, string desc, string date) {
    string sql = "INSERT INTO FINANCE (TYPE, AMOUNT, DESC, DATE) VALUES ('" + type + "', " + to_string(amount) + ", '" + desc + "', '" + date + "');";
    sqlite3_exec(db, sql.c_str(), NULL, 0, NULL);
}

vector<string> GymDatabase::GetAllStudents() {
    vector<string> list;
    sqlite3_stmt* stmt;
    string sql = "SELECT * FROM STUDENTS";

    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, NULL) == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            int id = sqlite3_column_int(stmt, 0);
            const unsigned char* nom = sqlite3_column_text(stmt, 1);
            list.push_back("ETUDIANT: " + string((char*)nom) + " (ID: " + to_string(id) + ")");
        }
    }
    sqlite3_finalize(stmt);
    return list;
}

vector<string> GymDatabase::GetHistory() {
    vector<string> list;
    sqlite3_stmt* stmt;
    string sql = "SELECT * FROM FINANCE ORDER BY ID DESC LIMIT 50";

    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, NULL) == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            const unsigned char* type = sqlite3_column_text(stmt, 1);
            double amount = sqlite3_column_double(stmt, 2);
            const unsigned char* desc = sqlite3_column_text(stmt, 3);

            string entry = string((char*)type) + ": " + to_string((int)amount) + " DH | " + string((char*)desc);
            list.push_back(entry);
        }
    }
    sqlite3_finalize(stmt);
    return list;
}