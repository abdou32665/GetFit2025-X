#ifndef FACTURE22_H
#define FACTURE22_H

#include <string>
using namespace std;

const int MAX_INSCRIPTIONS_FACT22 = 50;
const int MAX_PAIEMENTS_FACT22 = 50;

class Facture22 {
private:
    int id;
    double montant;
    string dateEmission;
    int statut;
    int idsInscriptions[MAX_INSCRIPTIONS_FACT22];
    int nbInscriptions;
    int idsPaiements[MAX_PAIEMENTS_FACT22];
    int nbPaiements;

public:
    Facture22();
    Facture22(int id, double montant, const string& dateEmission);

    int getId() const;
    double getMontant() const;
    string getDateEmission() const;
    int getStatut() const;

    void setId(int id);
    void setMontant(double m);
    void setDateEmission(const string& d);

    void ajouterInscription(int idInscription);
    void ajouterPaiement(int idPaiement);
    int getNbInscriptions() const;
    int getNbPaiements() const;

    void mettreAJourStatut(double totalPaye);

    string getInfo() const;
};

#endif