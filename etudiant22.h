#ifndef ETUDIANT22_H
#define ETUDIANT22_H

#include "personne22.h"
#include <string>
using namespace std;

class Etudiant22 : public Personne22 {
private:
    string filiere;
    string niveau;
    bool hasSubscription;
    string subType; // "None", "Monthly", "Yearly"

public:
    Etudiant22();
    Etudiant22(int id, const string& nom, const string& prenom,
        const string& email, const string& telephone,
        const string& filiere, const string& niveau);

    void setSubscription(bool status, string type);
    bool getHasSubscription() const;
    string getSubType() const;
    string getInfo() const override;
};
#endif