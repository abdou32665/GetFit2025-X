#pragma once
#include <string>
#include <vector>

using namespace std;

class BioHealth {
public:
    // --- BASIC CALCULATIONS ---
    static double CalculerIMC(double poids, double taille);
    static string AnalyserIMC(double imc);

    // This function was missing in the new version, but exists in your "Old" cpp
    static string GenererRegime(double imc);

    // --- ADVANCED NUTRITION ENGINE ---
    static double CalculerBMR(double poids, double tailleCm, int age, string sexe);
    static string GenererPlanNutritionnel(double calories, string objectif);
};