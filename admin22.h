#ifndef ADMIN22_H
#define ADMIN22_H

#include "personne22.h"
#include <string>
using namespace std;

class Admin22 : public Personne22 {
private:
    string role;

public:
    Admin22();
    Admin22(int id, const string& nom, const string& prenom,
            const string& email, const string& telephone,
            const string& role);

    string getRole() const;
    void setRole(const string& r);

    // CHANGED: Returns a string instead of printing with cout
    string getInfo() const; 
};

#endif