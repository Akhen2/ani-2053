#include <iostream>
#include <string>
#include <vector>
#include <sstream>

// Structure qui représente une modification
struct Patch
{
    std::string nom;

    int lignes = 0;
    int contacts = 0;
    int touchees = 0;
    int risque = 0;

    std::string verdict;
};

// Programme principal
int main()
{
    std::vector<Patch> modifications;

    Patch patchActuel;

    // Indique si une modification est en cours
    bool patchOuvert = false;

    // Indique si un fichier est en cours de lecture
    bool fichierOuvert = false;

    // Indique si le fichier est nouveau ou existant
    bool fichierExistant = false;

    // Indique si un bloc de modifications est ouvert
    bool blocOuvert = false;

    std::string ligne;

    // Lire les lignes jusqu'à la fin de l'entrée
    while (std::getline(std::cin, ligne))
    {
        // Ignorer les lignes vides
        if (ligne.empty())
        {
            continue;
        }

        // Nouvelle modification
        if (ligne.find("PATCH ") == 0)
        {
            // Enregistrer la modification précédente
            if (patchOuvert)
            {
                patchActuel.risque =
                    patchActuel.contacts + patchActuel.touchees;

                if (patchActuel.touchees == 0)
                {
                    patchActuel.verdict = "AJOUT";
                }
                else
                {
                    patchActuel.verdict = "MODIFICATION";
                }

                modifications.push_back(patchActuel);
            }

            // Initialiser une nouvelle modification
            std::stringstream flux(ligne);

            std::string mot;
            flux >> mot;

            patchActuel = Patch();

            flux >> patchActuel.nom;

            patchOuvert = true;

            // Un nouveau PATCH ferme le fichier précédent
            fichierOuvert = false;
            blocOuvert = false;
        }

        // Nouveau fichier
        else if (ligne.find("FICHIER ") == 0)
        {
            std::stringstream flux(ligne);

            std::string mot;
            std::string nomFichier;
            std::string typeFichier;

            flux >> mot >> nomFichier >> typeFichier;

            // Le nouveau fichier ferme le bloc précédent
            blocOuvert = false;

            fichierOuvert = true;

            // Vérifier si le fichier est existant
            if (typeFichier == "EXISTANT")
            {
                fichierExistant = true;
            }
            else
            {
                fichierExistant = false;
            }
        }

        // Lire les lignes du fichier
        else if (fichierOuvert && patchOuvert)
        {
            char signe = ligne[0];

            // Ligne ajoutée ou supprimée
            if (signe == '+' || signe == '-')
            {
                // Chaque ajout ou suppression compte dans LIGNES
                patchActuel.lignes++;

                // Une suppression dans un fichier existant
                // compte dans TOUCHEES
                if (fichierExistant && signe == '-')
                {
                    patchActuel.touchees++;
                }

                // Compter les contacts uniquement
                // dans les fichiers existants
                if (fichierExistant)
                {
                    // Si aucun bloc n'est ouvert,
                    // on commence un nouveau contact
                    if (!blocOuvert)
                    {
                        patchActuel.contacts++;
                        blocOuvert = true;
                    }
                }
            }

            // Une ligne conservée ferme le bloc
            else if (signe == '=')
            {
                blocOuvert = false;
            }
        }
    }

    // Enregistrer la dernière modification
    if (patchOuvert)
    {
        patchActuel.risque =
            patchActuel.contacts + patchActuel.touchees;

        if (patchActuel.touchees == 0)
        {
            patchActuel.verdict = "AJOUT";
        }
        else
        {
            patchActuel.verdict = "MODIFICATION";
        }

        modifications.push_back(patchActuel);
    }

    // Si aucune modification n'a été trouvée
    if (modifications.empty())
    {
        std::cout << "AUCUN\n";
        return 0;
    }

    // Indices des modifications les plus intéressantes
    int indicePlusSur = 0;
    int indicePlusCourt = 0;

    // Afficher les résultats et rechercher les minimums
    for (int i = 0; i < static_cast<int>(modifications.size()); i++)
    {
        Patch p = modifications[i];

        std::cout << p.nom
                  << " LIGNES " << p.lignes
                  << " CONTACTS " << p.contacts
                  << " TOUCHEES " << p.touchees
                  << " RISQUE " << p.risque
                  << " VERDICT " << p.verdict
                  << "\n";

        // Chercher le plus petit risque
        // En cas d'égalité, le premier est conservé
        if (p.risque < modifications[indicePlusSur].risque)
        {
            indicePlusSur = i;
        }

        // Chercher le plus petit nombre de lignes
        // En cas d'égalité, le premier est conservé
        if (p.lignes < modifications[indicePlusCourt].lignes)
        {
            indicePlusCourt = i;
        }
    }

    // Afficher la modification la plus sûre
    std::cout << "LE_PLUS_SUR "
              << modifications[indicePlusSur].nom
              << "\n";

    // Afficher la modification la plus courte
    std::cout << "LE_PLUS_COURT "
              << modifications[indicePlusCourt].nom
              << "\n";

    return 0;
}