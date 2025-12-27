#pragma once
#include <string>
#include <iostream>
using namespace std;

class Materiel22 {
private:
    int id;
    string nom;
    int quantite;
    string etat;
public:
    Materiel22();
    Materiel22(int id, const string& nom, int quantite, const string& etat);

    // Getters
    int getId() const;
    string getNom() const;
    int getQuantite() const;
    string getEtat() const;

    // Setters
    void setId(int id);
    void setNom(const string& nom);
    void setQuantite(int q);
    void setEtat(const string& etat);

    string getInfo() const;
};