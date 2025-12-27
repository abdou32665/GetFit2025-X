#include "inscription22.h"
#include <string>
using namespace std;

Inscription22::Inscription22() : id(0), idEtudiant(0), idSeance(0), dateInscription(""), idFacture(-1) {}

Inscription22::Inscription22(int id, int idE, int idS, const string& date)
    : id(id), idEtudiant(idE), idSeance(idS), dateInscription(date), idFacture(-1) {
}

// Getters and Setters
int Inscription22::getId() const { return id; }
int Inscription22::getIdEtudiant() const { return idEtudiant; }
int Inscription22::getIdSeance() const { return idSeance; }
string Inscription22::getDateInscription() const { return dateInscription; }
int Inscription22::getIdFacture() const { return idFacture; }
void Inscription22::setId(int id) { this->id = id; }
void Inscription22::setIdEtudiant(int idE) { idEtudiant = idE; }
void Inscription22::setIdSeance(int idS) { idSeance = idS; }
void Inscription22::setDateInscription(const string& d) { dateInscription = d; }
void Inscription22::setIdFacture(int idF) { idFacture = idF; }

string Inscription22::getInfo() const { return "Inscription #" + to_string(id); }