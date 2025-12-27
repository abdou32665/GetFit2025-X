#ifndef COACH22_H
#define COACH22_H

#include "personne22.h"
#include <string>
using namespace std;

class Coach22 : public Personne22 {
private:
    string specialite;

public:
    Coach22();
    Coach22(int id, const string& nom, const string& prenom,
        const string& email, const string& telephone,
        const string& specialite);

    string getSpecialite() const;
    void setSpecialite(const string& s);

    string getInfo() const;
};

#endif