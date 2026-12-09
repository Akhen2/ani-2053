#include <iostream>
#include <string>
#include <vector>

// Structure représentant un défaut du moteur
struct Defaut
{
    std::string nom;

    std::string droit;
    std::string temoin;
    std::string genre;

    int correction;
    int livraison;
    int fichiers;

    std::string commentaire;
    std::string reversible;
    std::string retrait;
};

// Détermine la décision à prendre pour un défaut
std::string determinerDecision(const Defaut& d)
{
    // Première règle : on n'a pas le droit de modifier le moteur
    if (d.droit == "NON")
    {
        return "CONTOURNER";
    }

    // Deuxième règle : on ne possède pas de programme témoin
    if (d.temoin == "NON")
    {
        return "CHERCHER";
    }

    // Troisième règle : la correction prend trop de temps
    if (d.correction > d.livraison)
    {
        return "CONTOURNER_ET_TICKET";
    }

    // Quatrième règle : on peut corriger le moteur
    return "DESCENDRE";
}

// Évalue la qualité d'un contournement
std::string evaluerContournement(const Defaut& d)
{
    // Sans commentaire, le contournement est silencieux
    if (d.commentaire == "NON")
    {
        return "SILENCIEUX";
    }

    // Plusieurs fichiers ou absence de réversibilité
    if (d.fichiers > 1 || d.reversible == "NON")
    {
        return "DEUXIEME_COUCHE";
    }

    // Absence de condition de retrait
    if (d.retrait == "NON")
    {
        return "SANS_RETRAIT";
    }

    // Toutes les conditions sont respectées
    return "HONNETE";
}

int main()
{
    int n;

    // Lecture du nombre de défauts
    std::cin >> n;

    std::vector<Defaut> defauts;

    // Lecture des informations de chaque défaut
    for (int i = 0; i < n; i++)
    {
        Defaut d;

        std::string mot;

        std::cin >> d.nom;

        std::cin >> mot >> d.droit;
        std::cin >> mot >> d.temoin;
        std::cin >> mot >> d.genre;

        std::cin >> mot >> d.correction;
        std::cin >> mot >> d.livraison;

        std::cin >> mot >> d.fichiers;

        std::cin >> mot >> d.commentaire;
        std::cin >> mot >> d.reversible;
        std::cin >> mot >> d.retrait;

        defauts.push_back(d);
    }

    // Compteurs des différentes décisions
    int descendre = 0;
    int contourner = 0;
    int chercher = 0;
    int honnetes = 0;

    // Traitement de chaque défaut
    for (int i = 0; i < n; i++)
    {
        Defaut d = defauts[i];

        // Déterminer la décision
        std::string decision = determinerDecision(d);

        std::cout << d.nom << " " << decision;

        // Si on contourne, on évalue le contournement
        if (decision == "CONTOURNER" ||
            decision == "CONTOURNER_ET_TICKET")
        {
            contourner++;

            std::string qualite = evaluerContournement(d);

            std::cout << " " << qualite;

            // Compter les contournements honnêtes
            if (qualite == "HONNETE")
            {
                honnetes++;
            }

            // Ajouter ANNONCER pour une conception
            if (d.genre == "CONCEPTION")
            {
                std::cout << " ANNONCER";
            }
        }
        else if (decision == "DESCENDRE")
        {
            descendre++;
        }
        else if (decision == "CHERCHER")
        {
            chercher++;
        }

        std::cout << "\n";
    }

    // Affichage des statistiques finales
    std::cout << "DESCENDRE " << descendre << "\n";
    std::cout << "CONTOURNER " << contourner << "\n";
    std::cout << "CHERCHER " << chercher << "\n";
    std::cout << "HONNETES " << honnetes << "\n";

    return 0;
}
