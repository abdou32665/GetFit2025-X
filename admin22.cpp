#include "admin22.h"
// #include <iostream>  <-- Removed, we don't use cout anymore
using namespace std;

Admin22::Admin22() : Personne22(), role("") {}

Admin22::Admin22(int id, const string& nom, const string& prenom,
                 const string& email, const string& telephone,
                 const string& role)
: Personne22(id, nom, prenom, email, telephone),
  role(role) {}

string Admin22::getRole() const { return role; }
void Admin22::setRole(const string& r) { role = r; }

// CHANGED: This now returns text to the UI
string Admin22::getInfo() const {
    // Note: You must also change Personne22 to have a getInfo() function!
    // If Personne22 still uses 'afficher', replace the line below with: 
    // return "Admin Role: " + role;
    
    return Personne22::getInfo() + " | Admin Role: " + role;
}