#include "planning22.h"
#include <string>
using namespace std;

Planning22::Planning22() : id(0), nbSeances(0) {
    for (int i = 0; i < MAX_SEANCES22; ++i) idsSeances[i] = 0;
}

Planning22::Planning22(int id) : id(id), nbSeances(0) {
    for (int i = 0; i < MAX_SEANCES22; ++i) idsSeances[i] = 0;
}

int Planning22::getId() const { return id; }
int Planning22::getNbSeances() const { return nbSeances; }

int Planning22::getIdSeance(int index) const {
    if (index >= 0 && index < nbSeances) return idsSeances[index];
    return -1;
}

void Planning22::setId(int id) { this->id = id; }

void Planning22::ajouterSeance(int idSeance) {
    if (nbSeances < MAX_SEANCES22) {
        idsSeances[nbSeances] = idSeance;
        nbSeances++;
    }
}

string Planning22::getInfo() const {
    return "Planning [" + to_string(id) + "] Nombre de Seances: " + to_string(nbSeances);
}