#include "paiement22.h"
#include <string>
using namespace std;

Paiement22::Paiement22()
    : id(0), montant(0.0), datePaiement(""), methode(0), idFacture(0) {
}

Paiement22::Paiement22(int id, double montant, const string& datePaiement,
    int methode, int idFacture)
    : id(id), montant(montant), datePaiement(datePaiement),
    methode(methode), idFacture(idFacture) {
}

int Paiement22::getId() const { return id; }
double Paiement22::getMontant() const { return montant; }
string Paiement22::getDatePaiement() const { return datePaiement; }
int Paiement22::getMethode() const { return methode; }
int Paiement22::getIdFacture() const { return idFacture; }

void Paiement22::setId(int id) { this->id = id; }
void Paiement22::setMontant(double m) { montant = m; }
void Paiement22::setDatePaiement(const string& d) { datePaiement = d; }
void Paiement22::setMethode(int m) { methode = m; }
void Paiement22::setIdFacture(int idF) { idFacture = idF; }

string Paiement22::getInfo() const {
    return "Paiement [" + to_string(id) + "] " + to_string(montant) +
        "DH | Date: " + datePaiement + " | FactureID: " + to_string(idFacture);
}