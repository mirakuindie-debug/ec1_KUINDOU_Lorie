// devis.cpp -- EXERCICE 4 : A COMPLETER (lire devis.hpp, qui contient les specifications)
#include "devis.hpp"
#include "montants.hpp"
#include <limits>
#include <cstddef>  


// montantLigne, montantRemise, montantTVA (exercice 1)

bool validerLigne(const Ligne& l, std::string& erreur)
{
    //Designation vide 
    if(l.designation.empty()){
        erreur = "designation vide";
        return false;
    }
    //Unite abscente de UNITES_AUTORISEES
    bool uniteValide = false;
    for (const std::string& u : UNITES_AUTORISEES){
        if (l.unite ==u){
            uniteValide = true;
            break;
        }
    }
    if (!uniteValide){
        erreur = "unite inconnue :" +l.unite;
        return false;
    }

    //quantite <=0
    if (l.quantite <= 0){
        erreur = "quantiteinvalide ";
        return false;
    }
    //personne <= 0
    if (l.personnes <=0){
        erreur = "nombre de personne Invalide";
        return false;
    }

    //prixUnitaire <=0
    if (l.prixUnitaire <= 0){
        erreur ="Prix unitaire invalide";
        return false;
    }


    // fourniture avec personnes !=1
    if (l.genre==Genre::Fourniture && l.personnes!=1){
        erreur = "personnes doit valoir 1 pour une fourniture";
        return false;
    }
   //main-d'oeuvre dont unité n'est ni j ni h
   if (l.genre==Genre::MainOeuvre && l.unite !="j" && l.unite !="h"){
    erreur ="unite de main-d'oeuvre : j ou h ";
    return false;
   }
   erreur.clear();
   return true;
}



bool sousTotal(const Section& s, Montant& resultat, std::string& erreur)
{
    if (s.lignes.empty()) {
        resultat = 0;
        erreur.clear();
        return true;
    }

    const std::int64_t MAX = std::numeric_limits<std::int64_t>::max();
    Montant somme = 0;

    for (std::size_t i = 0; i < s.lignes.size(); ++i) {
        std::string motif;
        Montant montantL = 0;

        if (!validerLigne(s.lignes[i], motif)) {
            erreur = "ligne " + std::to_string(i + 1) + " : " + motif;
            return false;
        }

         if (!montantLigne(s.lignes[i].quantite, s.lignes[i].personnes, s.lignes[i].prixUnitaire, montantL, motif)) {
            erreur = "ligne " + std::to_string(i + 1) + " : " + motif;
            return false;
        }

        if (somme > MAX - montantL) {
            erreur = "depassement de capacite";
            return false;
        }
        somme += montantL;
    }

    resultat = somme;
    erreur.clear();
    return true;
}



bool calculerDevis(const Devis& d, Totaux& totaux, std::vector<Montant>& sousTotaux,
                   std::string& erreur)
{
    if (d.sections.empty()) {
        erreur = "devis vide";
        return false;
    }

    if (d.remiseCentiemes < 0 || d.remiseCentiemes > TAUX_MAX_CENTIEMES) {
        erreur = "remise invalide";
        return false;
    }

    const std::int64_t MAX = std::numeric_limits<std::int64_t>::max();
    Totaux resTotaux{};
    std::vector<Montant> resSousTotaux;
    resSousTotaux.reserve(d.sections.size());

    for (std::size_t i = 0; i < d.sections.size(); ++i) {
        Montant st = 0;
        std::string motif;

        if (!sousTotal(d.sections[i], st, motif)) {
            erreur = "section " + std::to_string(i + 1) + " : " + motif;
            return false;
        }

        if (resTotaux.htBrut > MAX - st) {
            erreur = "depassement de capacite";
            return false;
        }

        resTotaux.htBrut += st;
        resSousTotaux.push_back(st);
    }
    if (resTotaux.htBrut == 0) {
        erreur = "devis vide";
        return false;
    }

    resTotaux.remise = montantRemise(resTotaux.htBrut, d.remiseCentiemes);
    resTotaux.htNet  = resTotaux.htBrut - resTotaux.remise;
    resTotaux.tva    = montantTVA(resTotaux.htNet, d.exonere);

    if (resTotaux.htNet > MAX - resTotaux.tva) {
        erreur = "depassement de capacite";
        return false;
    }
    resTotaux.ttc = resTotaux.htNet + resTotaux.tva;

    // Succes : on met a jour les parametres de sortie
    totaux = resTotaux;
    sousTotaux = resSousTotaux;
    erreur.clear();
    return true;
}

const Ligne* ligneLaPlusChere(const Section& s)
{
    if (s.lignes.empty()) {
        return nullptr;
    }

    const Ligne* maxLigne = &s.lignes[0];
    Montant maxMontant = montantBrut(s.lignes[0]);

    for (std::size_t i = 1; i < s.lignes.size(); ++i) {
        Montant courant = montantBrut(s.lignes[i]);
        if (courant > maxMontant) {
            maxMontant = courant;
            maxLigne = &s.lignes[i];


         maxLigne = &s.lignes[i];
        }
    }

    return maxLigne;
}

void trierParMontantDecroissant(Section& s)
{
    if (s.lignes.size() < 2) {
        return;
    }

    // Tri par insertion (naturellement stable : on decale uniquement si strictement <)
    for (std::size_t i = 1; i < s.lignes.size(); ++i) {
        Ligne cle = s.lignes[i];
        Montant mCle = montantBrut(cle);
        std::size_t j = i;

        while (j > 0 && montantBrut(s.lignes[j - 1]) < mCle) {
            s.lignes[j] = s.lignes[j - 1];
            --j;
        }
        s.lignes[j] = cle;
    }
}

