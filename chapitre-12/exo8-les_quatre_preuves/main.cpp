#include <iostream>
#include <string>
#include <vector>

// Programme principal
int main()
{
    int coutTotal = 0;
    int verdict = 0;

    // Indique si une preuve a déjà échoué
    bool premierEchec = false;

    // Variables pour les avertissements
    int avertissementsAvant;
    int avertissementsApres;

    // Variables pour les tests
    int totalTests;
    int echecsTests;

    // Variables pour les captures
    int hauteur;
    int largeur;

    // Variables pour l'utilisation
    std::string usage;

    // Lire les avertissements
    std::cin >> usage
             >> avertissementsAvant
             >> avertissementsApres;

    // Lire les résultats des tests
    std::cin >> usage
             >> totalTests
             >> echecsTests;

    // Lire les dimensions des captures
    std::cin >> usage >> hauteur >> largeur;

    // Stocker la capture avant
    std::vector<std::string> captureAvant(hauteur);

    for (int i = 0; i < hauteur; i++)
    {
        std::cin >> captureAvant[i];
    }

    // Stocker la capture après
    std::vector<std::string> captureApres(hauteur);

    for (int i = 0; i < hauteur; i++)
    {
        std::cin >> captureApres[i];
    }

    // Lire le résultat de l'utilisation
    std::cin >> usage >> usage;

    // ==========================================
    // PREUVE 1 : COMPILATION
    // Coût : 30 secondes
    // ==========================================

    if (!premierEchec)
    {
        coutTotal += 30;

        if (avertissementsApres <= avertissementsAvant)
        {
            std::cout << "1 COMPILATION OK\n";
        }
        else
        {
            int difference =
                avertissementsApres - avertissementsAvant;

            std::cout << "1 COMPILATION ECHEC +"
                      << difference << "\n";

            premierEchec = true;
            verdict = 1;
        }
    }

    // ==========================================
    // PREUVE 2 : TESTS
    // Coût : 60 secondes
    // ==========================================

    if (!premierEchec)
    {
        coutTotal += 60;

        if (totalTests == 0)
        {
            std::cout << "2 TESTS ECHEC AUCUN_TEST\n";

            premierEchec = true;
            verdict = 2;
        }
        else if (echecsTests > 0)
        {
            std::cout << "2 TESTS ECHEC "
                      << echecsTests << "\n";

            premierEchec = true;
            verdict = 2;
        }
        else
        {
            std::cout << "2 TESTS OK "
                      << totalTests << "\n";
        }
    }
    else
    {
        std::cout << "2 TESTS NON_JOUEE\n";
    }

    // ==========================================
    // PREUVE 3 : CAPTURES
    // Coût : 180 secondes
    // ==========================================

    if (!premierEchec)
    {
        coutTotal += 180;

        int difference = 0;

        // Position du premier pixel différent
        int premiereLigne = -1;
        int premiereColonne = -1;

        // Comparer les deux captures pixel par pixel
        for (int i = 0; i < hauteur; i++)
        {
            for (int j = 0; j < largeur; j++)
            {
                if (captureAvant[i][j] != captureApres[i][j])
                {
                    difference++;

                    // Mémoriser uniquement le premier écart
                    if (premiereLigne == -1)
                    {
                        premiereLigne = i + 1;
                        premiereColonne = j + 1;
                    }
                }
            }
        }

        // Aucune différence
        if (difference == 0)
        {
            std::cout << "3 CAPTURES OK\n";
        }
        else
        {
            std::cout << "3 CAPTURES ECHEC "
                      << difference << " "
                      << premiereLigne << " "
                      << premiereColonne << "\n";

            premierEchec = true;
            verdict = 3;
        }
    }
    else
    {
        std::cout << "3 CAPTURES NON_JOUEE\n";
    }

    // ==========================================
    // PREUVE 4 : USAGE
    // Coût : 600 secondes
    // ==========================================

    if (!premierEchec)
    {
        coutTotal += 600;

        if (usage == "RAS")
        {
            std::cout << "4 USAGE OK\n";
        }
        else
        {
            std::cout << "4 USAGE ECHEC\n";

            premierEchec = true;
            verdict = 4;
        }
    }
    else
    {
        std::cout << "4 USAGE NON_JOUEE\n";
    }

    // ==========================================
    // AFFICHAGE DU BILAN
    // ==========================================

    std::cout << "COUT " << coutTotal << "\n";

    if (premierEchec)
    {
        std::cout << "VERDICT CASSE "
                  << verdict << "\n";
    }
    else
    {
        std::cout << "VERDICT RIEN_CASSE\n";
    }

    return 0;
}