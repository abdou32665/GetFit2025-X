#include "coach22.h"
using namespace std;

Coach22::Coach22() : Personne22(), specialite("") {}

Coach22::Coach22(int id, const string& nom, const string& prenom,
    const string& email, const string& telephone,
    const string& specialite)
    : Personne22(id, nom, prenom, email, telephone),
    specialite(specialite) {
}

string Coach22::getSpecialite() const { return specialite; }
void Coach22::setSpecialite(const string& s) { specialite = s; }

string Coach22::getInfo() const {
    return Personne22::getInfo() + " | Coach Specialite: " + specialite;
}