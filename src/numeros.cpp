// numeros.cpp -- EXERCICE 2 : A COMPLETER (lire numeros.hpp, qui contient les specifications)
#include "numeros.hpp"
#include <cstddef> // Pour std::size_t

// Fonctions auxiliaires privees a ce fichier
namespace {

    bool estTypeValide(const std::string& type)
    {
        return type == "DEV" || type == "FAC" || type == "AV";
    }

    bool estUniquementChiffres(const std::string& s)
    {
        if (s.empty()) {
            return false;
        }
        for (char c : s) {
            if (c < '0' || c > '9') {
                return false;
            }
        }
        return true;
    }

} // namespace

std::string genererNumero(const std::string& type, int annee, int sequence)
{
    // Validation des parametres
    if (!estTypeValide(type) || annee < 2000 || annee > 2999 || sequence < 1 || sequence > 999999) {
        return "";
    }

    // Formatage de la sequence avec zeros a gauche jusqu'a 4 chiffres
    std::string seqStr = std::to_string(sequence);
    while (seqStr.length() < 4) {
        seqStr = "0" + seqStr;
    }

    // Assemblage final
    return type + "-" + std::to_string(annee) + "-" + seqStr;
}

bool analyserNumero(const std::string& texte, std::string& type, int& annee, int& sequence,
                    std::string& erreur)
{
    //Decouper sur '-' en gardant les morceaux vides
    std::vector<std::string> morceaux;
    std::size_t debut = 0;
    std::size_t pos = texte.find('-');

    while (pos != std::string::npos) {
        morceaux.push_back(texte.substr(debut, pos - debut));
        debut = pos + 1;
        pos = texte.find('-', debut);
    }
    morceaux.push_back(texte.substr(debut));

    //Controles dans l'ordre exact demande
    if (morceaux.size() != 3) {
        erreur = "format invalide";
        return false;
    }

    if (!estTypeValide(morceaux[0])) {
        erreur = "type inconnu";
        return false;
    }

    if (morceaux[1].length() != 4 || !estUniquementChiffres(morceaux[1])) {
        erreur = "annee invalide";
        return false;
    }
    int an = std::stoi(morceaux[1]);
    if (an < 2000 || an > 2999) {
        erreur = "annee invalide";
        return false;
    }

    if (morceaux[2].length() < 4 || morceaux[2].length() > 9 || !estUniquementChiffres(morceaux[2])) {
        erreur = "sequence invalide";
        return false;
    }
    int seq = std::stoi(morceaux[2]); // stoi gere les sequences avec des zeros a gauche
    if (seq <= 0) {
        erreur = "sequence invalide";
        return false;
    }

    // succes : on modifie les variables de sortie et on vide erreur
    type = morceaux[0];
    annee = an;
    sequence = seq;
    erreur.clear();
    return true;
}

bool sansTrou(const std::vector<std::string>& numeros, std::string& erreur)
{
    if (numeros.empty()) {
        erreur.clear();
        return true;
    }

    std::string typeRef;
    int anneeRef = 0;

    for (std::size_t i = 0; i < numeros.size(); ++i) {
        std::string typeCourant;
        std::string motif;
        int anneeCourante = 0;
        int seqCourante = 0;

        // 1. Verifier que le numero lui-meme est valide
        if (!analyserNumero(numeros[i], typeCourant, anneeCourante, seqCourante, motif)) {
            erreur = "numero invalide : " + numeros[i] + " (" + motif + ")";
            return false;
        }

        // 2. Verifier la coherence du type et de l'annee avec le premier element
        if (i == 0) {
            typeRef = typeCourant;
            anneeRef = anneeCourante;
        } else if (typeCourant != typeRef || anneeCourante != anneeRef) {
            erreur = "type ou annee different : " + numeros[i];
            return false;
        }

        // 3. Verifier l'ordre sequentiel (1, 2, 3...)
        int seqAttendue = static_cast<int>(i) + 1;
        if (seqCourante > seqAttendue) {
            erreur = "trou avant : " + numeros[i];
            return false;
        }
        if (seqCourante < seqAttendue) {
            erreur = "doublon ou desordre : " + numeros[i];
            return false;
        }
    }

    erreur.clear();
    return true;
}
