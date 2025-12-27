#include "seance22.h"
#include <string> 
using namespace std;

Seance22::Seance22()
    : id(0), dateHeure(""), dureeMinutes(0), lieu(""), idCoach(0), idSport(0) {
}

Seance22::Seance22(int id, const string& dateHeure, int dureeMinutes,
    const string& lieu, int idCoach, int idSport)
    : id(id), dateHeure(dateHeure), dureeMinutes(dureeMinutes),
    lieu(lieu), idCoach(idCoach), idSport(idSport) {
}

int Seance22::getId() const { return id; }
string Seance22::getDateHeure() const { return dateHeure; }
int Seance22::getDureeMinutes() const { return dureeMinutes; }
string Seance22::getLieu() const { return lieu; }
int Seance22::getIdCoach() const { return idCoach; }
int Seance22::getIdSport() const { return idSport; }

void Seance22::setId(int id) { this->id = id; }
void Seance22::setDateHeure(const string& d) { dateHeure = d; }
void Seance22::setDureeMinutes(int m) { dureeMinutes = m; }
void Seance22::setLieu(const string& l) { lieu = l; }
void Seance22::setIdCoach(int idCoach) { this->idCoach = idCoach; }
void Seance22::setIdSport(int idSport) { this->idSport = idSport; }

string Seance22::getInfo() const {
    return "Seance [" + to_string(id) + "] " + dateHeure + " (" + to_string(dureeMinutes) +
        " min) @ " + lieu + " | CoachID: " + to_string(idCoach) + " | SportID: " + to_string(idSport);
}