#include "facture22.h"
#include <string> 
using namespace std;

Facture22::Facture22()
    : id(0), montant(0.0), dateEmission(""), statut(0), nbInscriptions(0), nbPaiements(0) {
    for (int i = 0; i < MAX_INSCRIPTIONS_FACT22; ++i) idsInscriptions[i] = 0;
    for (int i = 0; i < MAX_PAIEMENTS_FACT22; ++i) idsPaiements[i] = 0;
}

Facture22::Facture22(int id, double montant, const string& dateEmission)
    : id(id), montant(montant), dateEmission(dateEmission), statut(0),
    nbInscriptions(0), nbPaiements(0) {
    for (int i = 0; i < MAX_INSCRIPTIONS_FACT22; ++i) idsInscriptions[i] = 0;
    for (int i = 0; i < MAX_PAIEMENTS_FACT22; ++i) idsPaiements[i] = 0;
}

int Facture22::getId() const { return id; }
double Facture22::getMontant() const { return montant; }
string Facture22::getDateEmission() const { return dateEmission; }
int Facture22::getStatut() const { return statut; }

void Facture22::setId(int id) { this->id = id; }
void Facture22::setMontant(double m) { montant = m; }
void Facture22::setDateEmission(const string& d) { dateEmission = d; }

void Facture22::ajouterInscription(int idInscription) {
    if (nbInscriptions < MAX_INSCRIPTIONS_FACT22) idsInscriptions[nbInscriptions++] = idInscription;
}
void Facture22::ajouterPaiement(int idPaiement) {
    if (nbPaiements < MAX_PAIEMENTS_FACT22) idsPaiements[nbPaiements++] = idPaiement;
}
int Facture22::getNbInscriptions() const { return nbInscriptions; }
int Facture22::getNbPaiements() const { return nbPaiements; }

void Facture22::mettreAJourStatut(double totalPaye) {
    if (totalPaye <= 0.0) statut = 0;
    else if (totalPaye < montant) statut = 1;
    else statut = 2;
}

string Facture22::getInfo() const {
    return "Facture #" + to_string(id) + " | Montant: " + to_string(montant) +
        " | Date: " + dateEmission + " | Statut: " + to_string(statut);
}