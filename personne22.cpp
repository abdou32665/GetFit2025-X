#include "personne22.h"
#include <string> // Required for to_string
// #include <iostream> <-- Removed (cout doesn't work in Forms)

using namespace std;

Personne22::Personne22() : id(0), nom(""), prenom(""), email(""), telephone("") {}

Personne22::Personne22(int id, const string& nom, const string& prenom,
                       const string& email, const string& telephone)
: id(id), nom(nom), prenom(prenom), email(email), telephone(telephone) {}

int Personne22::getId() const { return id; }
string Personne22::getNom() const { return nom; }
string Personne22::getPrenom() const { return prenom; }
string Personne22::getEmail() const { return email; }
string Personne22::getTelephone() const { return telephone; }

void Personne22::setId(int id) { this->id = id; }
void Personne22::setNom(const string& nom) { this->nom = nom; }
void Personne22::setPrenom(const string& prenom) { this->prenom = prenom; }
void Personne22::setEmail(const string& email) { this->email = email; }
void Personne22::setTelephone(const string& telephone) { this->telephone = telephone; }

// CHANGED: Now returns the info as a string so the UI can show it
string Personne22::getInfo() const {
    return "ID: " + to_string(id) + " | Name: " + nom + " " + prenom + 
           " | Email: " + email + " | Tel: " + telephone;
}