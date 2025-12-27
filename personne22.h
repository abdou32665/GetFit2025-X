#ifndef PERSONNE22_H
#define PERSONNE22_H

#include <string>
using namespace std;

class Personne22 {
protected:
    int id;
    string nom;
    string prenom;
    string email;
    string telephone;

public:
    Personne22();
    Personne22(int id, const string& nom, const string& prenom,
               const string& email, const string& telephone);

    int getId() const;
    string getNom() const;
    string getPrenom() const;
    string getEmail() const;
    string getTelephone() const;

    void setId(int id);
    void setNom(const string& nom);
    void setPrenom(const string& prenom);
    void setEmail(const string& email);
    void setTelephone(const string& telephone);

    // CHANGED: virtual void afficher() const; -> virtual string getInfo() const;
    // We need this to return text to the User Interface.
    virtual string getInfo() const;
};

#endif