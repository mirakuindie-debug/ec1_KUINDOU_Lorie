// montants.cpp -- EXERCICE 1 : A COMPLETER (lire montants.hpp, qui contient les specifications)
#include "montants.hpp"
#include <cstdint>
#include <string>
#include <iostream>
#include <limits>   // std::numeric_limits<std::int64_t>::max() donne le plus grand int64_t


bool montantLigne(std::int64_t quantite, std::int64_t personnes, Montant prixUnitaire,
                  Montant& resultat, std::string& erreur)
{
    if (quantite <= 0) {
        erreur = "quantite negative";
        return false;
    }
    if (personnes <= 0) {
        erreur = "personnes invalides";
        return false;
    }
    if (prixUnitaire < 0) {
        erreur = "prixUnitaire invalide";
        return false;
    }
    const std::int64_t max = std::numeric_limits<std::int64_t>::max();
    if (quantite > max / personnes) {
        erreur = "quantite x personnes depasse max int64_t";
        return false;
    }
    std::int64_t  sousTotal = quantite * personnes;
    if (sousTotal > max / prixUnitaire) {
        erreur = "sousTotal x prixUnitaire depasse max int64_t";
        return false;
    }
    resultat = sousTotal * prixUnitaire;
    erreur.clear();
    return true;
}





Montant appliquerTaux(Montant base, std::int64_t tauxCentiemes)
{
    return (base * tauxCentiemes + 5000) / 10000;
}

Montant montantRemise(Montant htBrut, std::int64_t remiseCentiemes)
{
    return appliquerTaux(htBrut, remiseCentiemes);//htbrut permet de calculer le montant de la 
    //remise en appliquant le taux de remise en centièmes à partir du montant brut hors taxes.

}

Montant montantTVA(Montant htNet, bool exonere)
{
    if (exonere){
        return 0;
    
    }
    return appliquerTaux (htNet, TAUX_TVA_CENTIEMES); //htNet permet de calculer le montant de la TVA en appliquant le taux de TVA 
    //en centièmes à partir du montant net hors taxes.
}


