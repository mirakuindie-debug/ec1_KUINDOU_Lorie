// lettres.cpp -- EXERCICE 3 : A COMPLETER (lire lettres.hpp, qui contient les specifications)
#include "lettres.hpp"

namespace {

// Tables fournies (inutile de les retaper).
const char* const UNITES[20] = {"zero", "un", "deux", "trois", "quatre", "cinq", "six", "sept",
                                "huit", "neuf", "dix", "onze", "douze", "treize", "quatorze",
                                "quinze", "seize", "dix-sept", "dix-huit", "dix-neuf"};
const char* const DIZAINES[7] = {"", "", "vingt", "trente", "quarante", "cinquante", "soixante"};

// Convertit un entier entre 1 et 99 en lettres
std::string sousCent(int n, bool final)
{
    if (n < 20) {
        return UNITES[n];
    }
    if (n < 70) {
        int d = n / 10;
        int u = n % 10;
        if (u == 0) {
            return DIZAINES[d];
        }
        if (u == 1) {
            return std::string(DIZAINES[d]) + " et un";
        }
        return std::string(DIZAINES[d]) + "-" + UNITES[u];
    }
    if (n < 80) {
        int reste = n - 60; // de 10 a 19
        if (reste == 11) {
            return "soixante et onze";
        }
        return std::string("soixante-") + UNITES[reste];
    }
    // De 80 a 99
    int reste = n - 80; // de 0 a 19
    if (reste == 0) {
        return final ? "quatre-vingts" : "quatre-vingt";
    }
    return std::string("quatre-vingt-") + UNITES[reste];
}

// Convertit un entier entre 1 et 999 en lettres
std::string sousMille(int n, bool final)
{
    if (n < 100) {
        return sousCent(n, final);
    }

    int c = n / 100;
    int r = n % 100;

    std::string prefixe = (c == 1) ? "cent" : (std::string(UNITES[c]) + " cent");

    if (r == 0) {
        if (c > 1 && final) {
            return prefixe + "s";
        }
        return prefixe;
    }

    return prefixe + " " + sousCent(r, final);
}

// Ajoute un morceau a la phrase en gerant l'espace separateur
void ajouterMorceau(std::string& resultat, const std::string& morceau)
{
    if (morceau.empty()) {
        return;
    }
    if (!resultat.empty()) {
        resultat += " ";
    }
    resultat += morceau;
}

}  // namespace

std::string enLettres(std::int64_t n)
{
    if (n < 0 || n > 999999999) {
        return "";
    }
    if (n == 0) {
        return "zero";
    }

    int millions = static_cast<int>(n / 1000000);
    int milliers = static_cast<int>((n / 1000) % 1000);
    int reste    = static_cast<int>(n % 1000);

    std::string resultat;

    // 1. Tranche des millions (bonus)
    if (millions > 0) {
        if (millions == 1) {
            ajouterMorceau(resultat, "un million");
        } else {
            // "million" est un nom, donc le nombre qui le precede prend l'accord final (ex: quatre-vingts millions)
            ajouterMorceau(resultat, sousMille(millions, true) + " millions");
        }
    }

    // 2. Tranche des milliers
    if (milliers > 0) {
        if (milliers == 1) {
            ajouterMorceau(resultat, "mille");
        } else {
            // "mille" est invariable et bloque l'accord du groupe qui le precede
            ajouterMorceau(resultat, sousMille(milliers, false) + " mille");
        }
    }

    // 3. Tranche des unites/dizaines/centaines
    if (reste > 0) {
        ajouterMorceau(resultat, sousMille(reste, true));
    }

    return resultat;
}

std::string montantEnLettres(Montant n)
{
    if (n < 0 || n > 999999999) {
        return "";
    }

    std::string texte = enLettres(n);

    if (n == 0 || n == 1) {
        return texte + " franc CFA";
    }

    // Bonus : un nombre rond de millions prend "de"
    if (n >= 1000000 && (n % 1000000 == 0)) {
        return texte + " de francs CFA";
    }

    return texte + " francs CFA";
}
