#pragma once
#include "etudiant22.h"
#include "coach22.h"
#include "admin22.h"
#include "sport22.h"
#include "materiel22.h"
#include "seance22.h"
#include "inscription22.h"
#include "facture22.h"
#include "paiement22.h"
#include <vector>
#include <string>

using namespace std;

class Application22 {
private:
    vector<Etudiant22> etudiants;
    vector<Coach22> coachs;
    vector<Admin22> admins;
    vector<Sport22> sports;
    vector<Materiel22> materiels;
    vector<Seance22> seances;
    vector<Inscription22> inscriptions;
    vector<Facture22> factures;
    vector<Paiement22> paiements;

    void saveStudents();
    void loadStudents();

public:
    Application22();

    // Adders
    void ajouterEtudiant(const Etudiant22& e);
    void ajouterCoach(const Coach22& c);
    void ajouterAdmin(const Admin22& a);
    void ajouterSport(const Sport22& s);
    void ajouterMateriel(const Materiel22& m);
    void ajouterSeance(const Seance22& s);
    void ajouterInscription(const Inscription22& i);
    void ajouterFacture(const Facture22& f);
    void ajouterPaiement(const Paiement22& p);

    // Getters for UI
    vector<Seance22> getSeances() const;
    vector<Coach22> getCoachs() const;
    vector<Etudiant22> getEtudiants() const; // <--- FIXED: Added this line

    // Logic
    void validerSouscription(int idEtudiant, string type);
    string getResumeString();
};