#include <iostream>
#include <string>

// Fonction appelée après une sauvegarde réussie
void Saved(bool& change, int& tempsEcoule)
{
    // La planche n'a plus de modification en attente
    change = false;

    // Recommencer à compter le temps depuis zéro
    tempsEcoule = 0;
}

int main()
{
    int intervalle;
    std::string document;

    // Lire l'intervalle et le chemin du document
    std::string mot;

    std::cin >> mot >> intervalle >> mot >> document;

    // Initialiser les variables du composant
    int tempsEcoule = 0;
    int instant = 0;

    bool change = false;
    bool disqueOK = true;

    // Initialiser les compteurs
    int sauvegardes = 0;
    int echecs = 0;

    // Lire les commandes jusqu'à la fin de l'entrée
    std::string commande;

    while (std::cin >> commande)
    {
        // Commande TOUCH
        if (commande == "TOUCH")
        {
            // La planche vient d'être modifiée
            change = true;
        }

        // Commande TICK
        else if (commande == "TICK")
        {
            int d;
            std::cin >> d;

            // Ignorer les durées nulles ou négatives
            if (d > 0)
            {
                tempsEcoule += d;
                instant += d;
            }

            // Vérifier si une sauvegarde est nécessaire
            if (change && tempsEcoule >= intervalle)
            {
                if (disqueOK)
                {
                    // La sauvegarde automatique réussit
                    std::cout << instant << " SECOURS\n";

                    sauvegardes++;

                    // Réinitialiser le composant
                    Saved(change, tempsEcoule);
                }
                else
                {
                    // La sauvegarde automatique échoue
                    std::cout << instant << " ECHEC\n";

                    echecs++;

                    // Ne pas appeler Saved()
                }
            }
        }

        // Commande CTRL_S
        else if (commande == "CTRL_S")
        {
            if (disqueOK)
            {
                // La sauvegarde manuelle réussit
                std::cout << instant << " MANUELLE\n";

                // Réinitialiser le composant
                Saved(change, tempsEcoule);
            }
            else
            {
                // La sauvegarde manuelle échoue
                std::cout << instant << " MANUELLE_ECHEC\n";

                echecs++;

                // Ne pas appeler Saved()
            }
        }

        // Commande DISQUE
        else if (commande == "DISQUE")
        {
            std::string etat;
            std::cin >> etat;

            if (etat == "PLEIN")
            {
                disqueOK = false;
            }
            else if (etat == "OK")
            {
                disqueOK = true;
            }
        }
    }

    // Déterminer le nom du fichier de secours
    std::string nomSecours;

    if (document == "-")
    {
        nomSecours = "planche-sans-nom.nkref.auto";
    }
    else
    {
        nomSecours = document + ".auto";
    }

    // Afficher les statistiques finales
    std::cout << "SAUVEGARDES " << sauvegardes << "\n";

    std::cout << "ECHECS " << echecs << "\n";

    // Vérifier s'il reste des modifications en attente
    if (change)
    {
        std::cout << "EN_ATTENTE OUI\n";
    }
    else
    {
        std::cout << "EN_ATTENTE NON\n";
    }

    std::cout << "SECOURS_NOM " << nomSecours << "\n";

    return 0;
}