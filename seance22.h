#ifndef SEANCE22_H
#define SEANCE22_H

#include <string>
using namespace std;

class Seance22 {
private:
    int id;
    string dateHeure;
    int dureeMinutes;
    string lieu;
    int idCoach;
    int idSport;

public:
    Seance22();
    Seance22(int id, const string& dateHeure, int dureeMinutes,
        const string& lieu, int idCoach, int idSport);

    int getId() const;
    string getDateHeure() const;
    int getDureeMinutes() const;
    string getLieu() const;
    int getIdCoach() const;
    int getIdSport() const;

    void setId(int id);
    void setDateHeure(const string& d);
    void setDureeMinutes(int m);
    void setLieu(const string& l);
    void setIdCoach(int idCoach);
    void setIdSport(int idSport);

    // CHANGED
    string getInfo() const;
};

#endif