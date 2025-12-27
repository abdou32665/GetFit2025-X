#ifndef SPORT22_H
#define SPORT22_H

#include <string>
using namespace std;

class Sport22 {
private:
    int id;
    string nom;
    string niveau;

public:
    Sport22();
    Sport22(int id, const string& nom, const string& niveau);

    int getId() const;
    string getNom() const;
    string getNiveau() const;

    void setId(int id);
    void setNom(const string& nom);
    void setNiveau(const string& niveau);

    // CHANGED: Returns text for the UI
    string getInfo() const;
};

#endif