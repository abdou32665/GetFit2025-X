#include "BioHealth.h"
#include <sstream>
#include <iomanip>

// --- BASIC CALCULATIONS ---
double BioHealth::CalculerIMC(double poids, double taille) {
    if (taille <= 0) return 0;
    return poids / (taille * taille);
}

string BioHealth::AnalyserIMC(double imc) {
    if (imc < 18.5) return "MAIGREUR (Augmenter l'apport)";
    if (imc < 25) return "POIDS IDÉAL (Maintenir)";
    if (imc < 30) return "SURPOIDS (Léger déficit calorique)";
    return "OBÉSITÉ (Consulter un spécialiste)";
}

// FIX: This function was missing in your previous file
string BioHealth::GenererRegime(double imc) {
    if (imc < 18.5) return "CONSEIL: Mangez plus de proteines et glucides complexes.";
    if (imc < 25) return "CONSEIL: Continuez votre alimentation équilibrée.";
    if (imc < 30) return "CONSEIL: Réduisez le sucre et faites 30min de cardio.";
    return "CONSEIL: Suivez un régime strict sans sel et sans sucre.";
}

// --- ADVANCED NUTRITION ENGINE ---
double BioHealth::CalculerBMR(double poids, double tailleCm, int age, string sexe) {
    // Mifflin-St Jeor Equation
    double bmr = (10 * poids) + (6.25 * tailleCm) - (5 * age);
    if (sexe == "Homme") bmr += 5;
    else bmr -= 161;
    return bmr * 1.375; // Moderate activity factor
}

string BioHealth::GenererPlanNutritionnel(double calories, string objectif) {
    stringstream ss;
    ss << "=== PLAN NUTRITIONNEL (" << (int)calories << " Kcal) ===\n";
    ss << "OBJECTIF: " << objectif << "\n\n";

    if (calories < 2000) {
        ss << "[PETIT DEJ]: Avoine (50g), 2 Oeufs, Fruit\n";
        ss << "[DEJEUNER]: Poulet (150g), Riz (100g), Legumes\n";
        ss << "[COLLATION]: Yaourt Grec, Amandes\n";
        ss << "[DINER]: Poisson blanc, Salade, Huile d'olive\n";
    }
    else if (calories < 3000) {
        ss << "[PETIT DEJ]: 3 Oeufs, Toast complet, Avocat\n";
        ss << "[DEJEUNER]: Boeuf 5% (200g), Pates (200g), Brocolis\n";
        ss << "[COLLATION]: Whey Protein, Banane, Beurre de cacahuète\n";
        ss << "[DINER]: Saumon, Quinoa, Haricots verts\n";
    }
    else {
        ss << "[PETIT DEJ]: Omelette 4 oeufs, Fromage, Avoine (100g)\n";
        ss << "[DEJEUNER]: Steak (250g), Riz (300g), Legumes\n";
        ss << "[COLLATION 1]: Sandwich Dinde, Fruit\n";
        ss << "[COLLATION 2]: Gainer Shake / Whey\n";
        ss << "[DINER]: Poulet, Patates Douces, Avocat\n";
    }

    return ss.str();
}