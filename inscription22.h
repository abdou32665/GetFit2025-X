#ifndef INSCRIPTION22_H
#define INSCRIPTION22_H
#include <string>
using namespace std;

class Inscription22 {
private:
    int id;
    int idEtudiant;
    int idSeance;
    string dateInscription;
    int idFacture;
public:
    Inscription22();
    Inscription22(int id, int idEtudiant, int idSeance, const string& dateInscription);

    int getId() const;
    int getIdEtudiant() const;
    int getIdSeance() const;
    string getDateInscription() const;
    int getIdFacture() const;

    void setId(int id);
    void setIdEtudiant(int idE);
    void setIdSeance(int idS);
    void setDateInscription(const string& d);
    void setIdFacture(int idF);

    string getInfo() const;
};
#endif