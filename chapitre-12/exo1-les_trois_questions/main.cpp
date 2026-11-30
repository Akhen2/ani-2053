#include <iostream>
#include <string>
#include <vector>

// Structure représentant un composant
struct Composant
{
    std::string nom;

    // Les besoins du composant
    std::vector<std::string> besoins;

    // Les parties que le composant modifie
    std::vector<std::string> parties;

    int nombreTests;

    // Résultats de l'analyse
    std::string lieu;
    std::string touche;
    std::string filet;
};

// Vérifier si un élément existe dans un vecteur
bool contient(const std::vector<std::string>& liste,
              const std::string& element)
{
    // Parcourir tous les éléments du vecteur
    for (int i = 0; i < static_cast<int>(liste.size()); i++)
    {
        if (liste[i] == element)
        {
            return true;
        }
    }

    return false;
}

// Déterminer où doit vivre le composant
std::string determinerLieu(const std::vector<std::string>& besoins)
{
    bool glue = false;
    bool decouper = false;

    // Parcourir les besoins du composant
    for (int i = 0; i < static_cast<int>(besoins.size()); i++)
    {
        // Vérifier les besoins qui nécessitent la glue
        if (besoins[i] == "FENETRE" ||
            besoins[i] == "SOURIS" ||
            besoins[i] == "CLAVIER" ||
            besoins[i] == "GPU")
        {
            glue = true;
        }

        // Vérifier les besoins qui nécessitent de découper
        if (besoins[i] == "DISQUE" ||
            besoins[i] == "HORLOGE" ||
            besoins[i] == "RESEAU")
        {
            decouper = true;
        }
    }

    // La GLUE est prioritaire
    if (glue)
    {
        return "GLUE";
    }

    // DECOUPER est prioritaire sur FICHIER_PUR
    if (decouper)
    {
        return "DECOUPER";
    }

    // Aucun besoin particulier
    return "FICHIER_PUR";
}

// Vérifier si le composant touche une partie intouchable
std::string verifierParties(
    const std::vector<std::string>& parties,
    const std::vector<std::string>& intouchables)
{
    // Parcourir les parties modifiées dans leur ordre d'entrée
    for (int i = 0; i < static_cast<int>(parties.size()); i++)
    {
        // Vérifier si cette partie est intouchable
        if (contient(intouchables, parties[i]))
        {
            return "REVOIR " + parties[i];
        }
    }

    return "INTACT";
}

int main()
{
    int k;

    std::string mot;

    // Lire la première ligne
    std::cin >> mot >> k;

    // Stocker les parties intouchables
    std::vector<std::string> intouchables;

    for (int i = 0; i < k; i++)
    {
        std::string partie;

        std::cin >> partie;

        intouchables.push_back(partie);
    }

    // Lire le nombre de composants
    int n;
    std::cin >> n;

    // Stocker tous les composants
    std::vector<Composant> composants;

    // Lire et analyser chaque composant
    for (int i = 0; i < n; i++)
    {
        Composant c;

        // Lire le nom du composant
        std::cin >> c.nom;

        // Lire les besoins
        int b;
        std::cin >> b;

        for (int j = 0; j < b; j++)
        {
            std::string besoin;

            std::cin >> besoin;

            c.besoins.push_back(besoin);
        }

        // Lire les parties modifiées
        int t;
        std::cin >> t;

        for (int j = 0; j < t; j++)
        {
            std::string partie;

            std::cin >> partie;

            c.parties.push_back(partie);
        }

        // Lire le nombre de tests existants
        std::cin >> c.nombreTests;

        // Déterminer le lieu du composant
        c.lieu = determinerLieu(c.besoins);

        // Vérifier les parties intouchables
        c.touche = verifierParties(c.parties, intouchables);

        // Déterminer l'état des tests
        if (c.nombreTests == 0)
        {
            c.filet = "FILET_D_ABORD";
        }
        else
        {
            c.filet = "FILET_EXISTANT";
        }

        // Ajouter le composant au vecteur
        composants.push_back(c);
    }

    // Initialiser les compteurs
    int purs = 0;
    int aRevoir = 0;
    int filetsAPoser = 0;

    // Stocker les noms des composants prêts
    std::vector<std::string> prets;

    // Afficher les résultats de chaque composant
    for (int i = 0; i < static_cast<int>(composants.size()); i++)
    {
        std::cout << composants[i].nom << " "
                  << composants[i].lieu << " "
                  << composants[i].touche << " "
                  << composants[i].filet << "\n";

        // Compter les composants purs
        if (composants[i].lieu == "FICHIER_PUR")
        {
            purs++;
        }

        // Compter les composants à revoir
        if (composants[i].touche != "INTACT")
        {
            aRevoir++;
        }

        // Compter les composants sans tests
        if (composants[i].filet == "FILET_D_ABORD")
        {
            filetsAPoser++;
        }

        // Un composant est prêt s'il est intact et testé
        if (composants[i].touche == "INTACT" &&
            composants[i].filet == "FILET_EXISTANT")
        {
            prets.push_back(composants[i].nom);
        }
    }

    // Afficher le nombre de composants purs
    std::cout << "PURS " << purs << "\n";

    // Afficher le nombre de composants à revoir
    std::cout << "A_REVOIR " << aRevoir << "\n";

    // Afficher le nombre de tests à poser
    std::cout << "FILETS_A_POSER " << filetsAPoser << "\n";

    // Afficher les composants prêts
    std::cout << "PRETS";

    if (prets.empty())
    {
        std::cout << " AUCUN";
    }
    else
    {
        for (int i = 0; i < static_cast<int>(prets.size()); i++)
        {
            std::cout << " " << prets[i];
        }
    }

    std::cout << "\n";

    return 0;
}