#ifndef PLANNING22_H
#define PLANNING22_H

#include <string>
using namespace std;

const int MAX_SEANCES22 = 50;

class Planning22 {
private:
    int id;
    int idsSeances[MAX_SEANCES22];
    int nbSeances;

public:
    Planning22();
    Planning22(int id);

    int getId() const;
    int getNbSeances() const;
    int getIdSeance(int index) const;

    void setId(int id);
    void ajouterSeance(int idSeance);

    // CHANGED
    string getInfo() const;
};

#endif