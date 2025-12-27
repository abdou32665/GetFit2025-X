#include "application22.h"
#include <sstream>
#include <fstream> 

using namespace std;

// Constructor
Application22::Application22() {
    loadStudents();
}

// --- PERSISTENCE LOGIC ---
void Application22::saveStudents() {
    ofstream file("db_students.txt");
    if (file.is_open()) {
        for (const auto& e : etudiants) {
            // Format: ID;Name;HasSubscription(1/0)
            file << e.getId() << ";" << e.getNom() << ";" << (e.getHasSubscription() ? "1" : "0") << "\n";
        }
        file.close();
    }
}

void Application22::loadStudents() {
    ifstream file("db_students.txt");
    string line;
    if (file.is_open()) {
        while (getline(file, line)) {
            try {
                size_t semi1 = line.find(';');
                if (semi1 == string::npos) continue;

                int id = stoi(line.substr(0, semi1));
                string rest = line.substr(semi1 + 1);

                size_t semi2 = rest.find(';');
                string nom = (semi2 == string::npos) ? rest : rest.substr(0, semi2);

                bool hasSub = false;
                if (semi2 != string::npos) {
                    // Check the 3rd column for '1'
                    if (rest.substr(semi2 + 1) == "1") hasSub = true;
                }

                Etudiant22 e(id, nom, "", "", "", "Standard", "");
                if (hasSub) e.setSubscription(true, "LIFETIME");
                etudiants.push_back(e);
            }
            catch (...) {}
        }
        file.close();
    }
}

// --- ADDERS ---
void Application22::ajouterEtudiant(const Etudiant22& e) { etudiants.push_back(e); saveStudents(); }
void Application22::ajouterCoach(const Coach22& c) { coachs.push_back(c); }
void Application22::ajouterAdmin(const Admin22& a) { admins.push_back(a); }
void Application22::ajouterSport(const Sport22& s) { sports.push_back(s); }
void Application22::ajouterMateriel(const Materiel22& m) { materiels.push_back(m); }
void Application22::ajouterSeance(const Seance22& s) { seances.push_back(s); }
void Application22::ajouterInscription(const Inscription22& i) { inscriptions.push_back(i); }
void Application22::ajouterFacture(const Facture22& f) { factures.push_back(f); }
void Application22::ajouterPaiement(const Paiement22& p) { paiements.push_back(p); }

// --- GETTERS ---
vector<Seance22> Application22::getSeances() const { return seances; }
vector<Coach22> Application22::getCoachs() const { return coachs; }
vector<Etudiant22> Application22::getEtudiants() const { return etudiants; } // <--- FIXED: Added this implementation

// --- LOGIC ---
void Application22::validerSouscription(int idEtudiant, string type) {
    for (auto& e : etudiants) {
        if (e.getId() == idEtudiant) {
            e.setSubscription(true, type);
            saveStudents(); // Updates the file immediately
            break;
        }
    }
}

string Application22::getResumeString() {
    return "System Operational.";
}