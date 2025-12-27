#include "sport22.h"
// #include <iostream> (Removed)
using namespace std;

Sport22::Sport22() : id(0), nom(""), niveau("") {}

Sport22::Sport22(int id, const string& nom, const string& niveau)
    : id(id), nom(nom), niveau(niveau) {
}

int Sport22::getId() const { return id; }
string Sport22::getNom() const { return nom; }
string Sport22::getNiveau() const { return niveau; }

void Sport22::setId(int id) { this->id = id; }
void Sport22::setNom(const string& nom) { this->nom = nom; }
void Sport22::setNiveau(const string& niveau) { this->niveau = niveau; }

string Sport22::getInfo() const {
    return "Sport [" + to_string(id) + "] " + nom + " (" + niveau + ")";
}