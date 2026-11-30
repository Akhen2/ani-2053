#include <iostream>
#include <string>
#include <vector>

// Structure qui représente un événement
struct Evenement
{
    int seconde;
    std::string type;
};

// Structure qui représente le composant de sauvegarde
struct Composant
{
    int intervalle;
    int tempsEcoule;
    bool change;
};

// Remet le composant à son état initial après une sauvegarde
void Saved(Composant& c)
{
    c.change = false;
    c.tempsEcoule = 0;
}

// Simule un changement sur le document
void Change(Composant& c)
{
    c.change = true;
}

// Simule Tick(1)
// Retourne true lorsqu'une sauvegarde automatique est nécessaire
bool Tick(Composant& c)
{
    // Augmenter le temps écoulé d'une seconde
    c.tempsEcoule++;

    // Vérifier si une sauvegarde est nécessaire
    if (c.change && c.tempsEcoule >= c.intervalle)
    {
        return true;
    }

    return false;
}

// Fonction qui simule un enregistrement
void Enregistrer(const std::string& chemin,
                 int changements,
                 int seconde,
                 const std::string& type)
{
    std::cout << seconde << " "
              << type << " "
              << chemin << " "
              << changements << "\n";
}

// Programme principal
int main()
{
    std::string mode;
    int intervalle;
    std::string document;

    // Lire le mode de fonctionnement
    std::cin >> mode >> mode;

    // Lire l'intervalle de sauvegarde
    std::cin >> mode >> intervalle;

    // Lire le chemin du document
    std::cin >> mode >> document;

    // Initialiser le chemin courant
    std::string cheminCourant = document;

    // Initialiser le composant
    Composant c;
    c.intervalle = intervalle;
    c.tempsEcoule = 0;
    c.change = false;

    // État du document
    bool etoile = false;

    // Nombre total de changements
    int totalChangements = 0;

    // Nombre de changements enregistrés dans le document initial
    int changementsDocument = 0;

    // Lire tous les événements
    std::vector<Evenement> evenements;

    Evenement e;

    while (std::cin >> e.seconde >> e.type)
    {
        evenements.push_back(e);
    }

    // Seconde actuelle
    int seconde = 0;

    // Indice de l'événement à traiter
    int indice = 0;

    // Indique si l'application est terminée
    bool termine = false;

    // Parcourir les secondes
    while (!termine)
    {
        // Traiter tous les événements de la seconde actuelle
        while (indice < static_cast<int>(evenements.size()) &&
               evenements[indice].seconde == seconde)
        {
            std::string type = evenements[indice].type;

            // FIN : arrêter immédiatement
            if (type == "FIN")
            {
                termine = true;
                break;
            }

            // CHANGE : le document est modifié
            if (type == "CHANGE")
            {
                totalChangements++;

                etoile = true;

                Change(c);
            }

            // CTRL_S : l'artiste enregistre
            else if (type == "CTRL_S")
            {
                Enregistrer(
                    cheminCourant,
                    totalChangements,
                    seconde,
                    "MANUEL"
                );

                // Si le chemin courant est le document initial,
                // ses changements enregistrés sont mis à jour.
                if (cheminCourant == document)
                {
                    changementsDocument = totalChangements;
                }

                // L'enregistrement manuel éteint l'étoile
                etoile = false;

                // Réinitialiser le composant
                Saved(c);
            }

            indice++;
        }

        // Ne pas appeler Tick après FIN
        if (termine)
        {
            break;
        }

        // Appeler Tick(1) à partir de la seconde 1
        if (seconde >= 1)
        {
            if (Tick(c))
            {
                // Construire le chemin du fichier de secours
                std::string cheminSecours =
                    cheminCourant + ".auto";

                // Écrire le fichier de secours
                Enregistrer(
                    cheminSecours,
                    totalChangements,
                    seconde,
                    "AUTO"
                );

                // En mode NAIF, le chemin courant change
                if (mode == "NAIF")
                {
                    cheminCourant = cheminSecours;

                    // La glue normale éteint l'étoile
                    etoile = false;
                }

                // En mode SEPARE, le chemin et l'étoile
                // ne changent pas.

                // Réinitialiser le composant
                Saved(c);
            }
        }

        // Passer à la seconde suivante
        seconde++;
    }

    // Afficher les informations finales
    std::cout << "FIN " << seconde << "\n";

    std::cout << "CHEMIN_COURANT "
              << cheminCourant << "\n";

    std::cout << "ETOILE "
              << (etoile ? "OUI" : "NON") << "\n";

    std::cout << "DOCUMENT "
              << changementsDocument
              << " SUR "
              << totalChangements << "\n";

    std::cout << "HORS_DOCUMENT "
              << totalChangements - changementsDocument
              << "\n";

    return 0;
}