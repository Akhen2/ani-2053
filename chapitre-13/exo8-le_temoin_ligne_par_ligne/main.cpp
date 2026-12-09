#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>

// Structure représentant une ligne du programme
struct Ligne
{
    int numero;
    std::string auteur;

    // Lignes dont cette ligne dépend
    std::vector<int> dependances;

    // Texte de la ligne
    std::string texte;

    // Indique si la ligne est conservée
    bool gardee;
};

// Vérifie si une ligne est présente dans la liste des lignes du défaut
bool estDansDefaut(int numero, const std::vector<int>& defaut)
{
    for (int i = 0; i < static_cast<int>(defaut.size()); i++)
    {
        if (defaut[i] == numero)
        {
            return true;
        }
    }

    return false;
}

// Vérifie si toutes les dépendances des lignes conservées sont présentes
bool compile(const std::vector<Ligne>& lignes)
{
    for (int i = 0; i < static_cast<int>(lignes.size()); i++)
    {
        // On examine uniquement les lignes conservées
        if (lignes[i].gardee)
        {
            // On vérifie chacune de leurs dépendances
            for (int j = 0; j < static_cast<int>(lignes[i].dependances.size()); j++)
            {
                int numeroDependance = lignes[i].dependances[j];

                // Si une dépendance a été supprimée, le programme ne compile plus
                if (!lignes[numeroDependance - 1].gardee)
                {
                    return false;
                }
            }
        }
    }

    return true;
}

// Vérifie si toutes les lignes nécessaires au défaut sont présentes
bool defautPresent(const std::vector<Ligne>& lignes,
                   const std::vector<int>& defaut)
{
    for (int i = 0; i < static_cast<int>(defaut.size()); i++)
    {
        int numero = defaut[i];

        // Si une ligne du défaut manque, le défaut a disparu
        if (!lignes[numero - 1].gardee)
        {
            return false;
        }
    }

    return true;
}

int main()
{
    int r;

    // Lecture de la liste des lignes nécessaires au défaut
    std::string mot;
    std::cin >> mot >> r;

    std::vector<int> defaut;

    for (int i = 0; i < r; i++)
    {
        int numero;
        std::cin >> numero;
        defaut.push_back(numero);
    }

    // Lecture du nombre de lignes du programme
    int n;
    std::cin >> n;

    // Suppression du retour à la ligne restant dans le flux
    std::string reste;
    std::getline(std::cin, reste);

    std::vector<Ligne> lignes;

    // Lecture de toutes les lignes du programme
    for (int i = 0; i < n; i++)
    {
        std::string contenu;
        std::getline(std::cin, contenu);

        std::stringstream ss(contenu);

        Ligne ligne;
        int d;

        // Lecture du numéro, de l'auteur et du nombre de dépendances
        ss >> ligne.numero >> ligne.auteur >> d;

        // Lecture des dépendances
        for (int j = 0; j < d; j++)
        {
            int numeroDependance;
            ss >> numeroDependance;

            ligne.dependances.push_back(numeroDependance);
        }

        // Lecture du texte restant de la ligne
        std::getline(ss, ligne.texte);

        // On retire uniquement l'espace séparateur avant le texte
        if (!ligne.texte.empty() && ligne.texte[0] == ' ')
        {
            ligne.texte.erase(0, 1);
        }

        // Au départ, toutes les lignes sont conservées
        ligne.gardee = true;

        lignes.push_back(ligne);
    }

    int essais = 0;
    int refus = 0;

    std::vector<int> decisives;

    // On essaie de supprimer les lignes de la dernière à la première
    for (int i = n - 1; i >= 0; i--)
    {
        essais++;

        // On retire temporairement la ligne
        lignes[i].gardee = false;

        // Première vérification : le programme compile-t-il ?
        if (!compile(lignes))
        {
            // Une dépendance manque : on remet la ligne
            lignes[i].gardee = true;
            refus++;
        }
        else
        {
            // Deuxième vérification : le défaut est-il toujours présent ?
            if (!defautPresent(lignes, defaut))
            {
                // Le défaut a disparu : la ligne est décisive
                lignes[i].gardee = true;
                decisives.push_back(lignes[i].numero);
            }

            // Sinon, la ligne reste supprimée
        }
    }

    // Tri des lignes décisives dans l'ordre croissant
    std::sort(decisives.begin(), decisives.end());

    // Comptage des lignes conservées
    int nombreGardees = 0;

    for (int i = 0; i < n; i++)
    {
        if (lignes[i].gardee)
        {
            nombreGardees++;
        }
    }

    // Affichage des lignes conservées
    for (int i = 0; i < n; i++)
    {
        if (lignes[i].gardee)
        {
            std::cout << lignes[i].numero << " "
                      << lignes[i].texte << "\n";
        }
    }

    // Affichage des statistiques
    std::cout << "LIGNES " << nombreGardees << "\n";
    std::cout << "ESSAIS " << essais << "\n";
    std::cout << "REFUS " << refus << "\n";

    // Affichage des lignes décisives
    std::cout << "DECISIVES";

    for (int i = 0; i < static_cast<int>(decisives.size()); i++)
    {
        std::cout << " " << decisives[i];
    }

    std::cout << "\n";

    // Recherche de la plus petite ligne décisive appartenant à APP
    int plusPetiteApp = -1;

    for (int i = 0; i < static_cast<int>(decisives.size()); i++)
    {
        int numero = decisives[i];

        if (lignes[numero - 1].auteur == "APP")
        {
            plusPetiteApp = numero;
            break;
        }
    }

    // Détermination du verdict
    if (plusPetiteApp != -1)
    {
        std::cout << "VERDICT REGARDEZ_LIGNE "
                  << plusPetiteApp << "\n";
    }
    else
    {
        std::cout << "VERDICT TEMOIN_A_ENVOYER\n";
    }

    return 0;
}
