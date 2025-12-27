#ifndef PAIEMENT22_H
#define PAIEMENT22_H

#include <string>
using namespace std;

class Paiement22 {
private:
    int id;
    double montant;
    string datePaiement;
    int methode; // 0 espece, 1 carte, 2 virement
    int idFacture;

public:
    Paiement22();
    Paiement22(int id, double montant, const string& datePaiement,
        int methode, int idFacture);

    int getId() const;
    double getMontant() const;
    string getDatePaiement() const;
    int getMethode() const;
    int getIdFacture() const;

    void setId(int id);
    void setMontant(double m);
    void setDatePaiement(const string& d);
    void setMethode(int m);
    void setIdFacture(int idF);

    // CHANGED
    string getInfo() const;
};

#endif