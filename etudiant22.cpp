#include "etudiant22.h"
using namespace std;

Etudiant22::Etudiant22() : Personne22(), filiere(""), niveau(""), hasSubscription(false), subType("None") {}

Etudiant22::Etudiant22(int id, const string& nom, const string& prenom,
    const string& email, const string& telephone,
    const string& filiere, const string& niveau)
    : Personne22(id, nom, prenom, email, telephone),
    filiere(filiere), niveau(niveau), hasSubscription(false), subType("None") {
}

void Etudiant22::setSubscription(bool status, string type) {
    hasSubscription = status;
    subType = type;
}
bool Etudiant22::getHasSubscription() const { return hasSubscription; }
string Etudiant22::getSubType() const { return subType; }

string Etudiant22::getInfo() const {
    return Personne22::getInfo() + " | Sub: " + subType;
}