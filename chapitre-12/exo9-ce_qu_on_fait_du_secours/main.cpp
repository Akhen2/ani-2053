#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>

// Programme principal
int main()
{
    std::string ligne;

    // Compteurs des différentes actions
    int proposes = 0;
    int effaces = 0;
    int lectureSeule = 0;

    // Lire les démarrages jusqu'à la fin de l'entrée
    while (std::getline(std::cin, ligne))
    {
        // Ignorer les lignes vides
        if (ligne.empty())
        {
            continue;
        }

        std::stringstream flux(ligne);

        std::string nom;
        std::string mot;
        std::string document;
        std::string secours;
        std::string verrou;

        // Lire les informations
        flux >> nom;

        flux >> mot >> document;
        flux >> mot >> secours;
        flux >> mot >> verrou;

        // Vérifier si les fichiers existent
        bool documentExiste = (document != "-");
        bool secoursExiste = (secours != "-");

        // Convertir les instants en entiers
        long long instantDocument = 0;
        long long instantSecours = 0;

        if (documentExiste)
        {
            instantDocument = std::stoll(document);
        }

        if (secoursExiste)
        {
            instantSecours = std::stoll(secours);
        }

        // Variable contenant l'action choisie
        std::string action;

        // ======================================
        // REGLE 1 : VERROU PRIS
        // ======================================

        if (verrou == "PRIS")
        {
            action = "LECTURE_SEULE";
            lectureSeule++;
        }

        // ======================================
        // REGLE 2 : AUCUN SECOURS
        // ======================================

        else if (!secoursExiste)
        {
            if (documentExiste)
            {
                action = "OUVRIR_DOCUMENT";
            }
            else
            {
                action = "PLANCHE_VIDE";
            }
        }

        // ======================================
        // REGLE 3 : SECOURS SANS DOCUMENT
        // ======================================

        else if (!documentExiste)
        {
            action = "PROPOSER SANS_NOM";
            proposes++;
        }

        // ======================================
        // REGLE 4 : SECOURS PERIME
        // ======================================

        else if (instantSecours <= instantDocument)
        {
            action = "EFFACER_SECOURS";
            effaces++;
        }

        // ======================================
        // REGLE 5 : SECOURS PLUS RECENT
        // ======================================

        else
        {
            // Calculer l'avance du secours en secondes
            long long avance = instantSecours - instantDocument;

            // Convertir en minutes et secondes
            long long minutes = avance / 60;
            long long secondes = avance % 60;

            std::stringstream duree;

            // Afficher les secondes sur deux chiffres
            duree << minutes << ":"
                  << std::setfill('0')
                  << std::setw(2)
                  << secondes;

            action = "PROPOSER " + duree.str();

            proposes++;
        }

        // Afficher le résultat du démarrage
        std::cout << nom << " " << action << "\n";
    }

    // Afficher les compteurs finaux
    std::cout << "PROPOSES " << proposes << "\n";
    std::cout << "EFFACES " << effaces << "\n";
    std::cout << "LECTURE_SEULE " << lectureSeule << "\n";

    return 0;
}
