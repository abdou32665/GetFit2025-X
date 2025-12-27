#include "materiel22.h"

Materiel22::Materiel22() : id(0), nom(""), quantite(0), etat("") {}

Materiel22::Materiel22(int id, const string& nom, int quantite, const string& etat)
    : id(id), nom(nom), quantite(quantite), etat(etat) {
}

// Getters
int Materiel22::getId() const { return id; }
string Materiel22::getNom() const { return nom; }
int Materiel22::getQuantite() const { return quantite; }
string Materiel22::getEtat() const { return etat; }

// Setters
void Materiel22::setId(int id) { this->id = id; }
void Materiel22::setNom(const string& nom) { this->nom = nom; }
void Materiel22::setQuantite(int q) { quantite = q; }
void Materiel22::setEtat(const string& etat) { this->etat = etat; }

string Materiel22::getInfo() const { return nom; }