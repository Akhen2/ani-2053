#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <map>
#include <set>

// Structure qui contient les informations d'un membre
struct Membre {
    bool declare = false;
    bool ecrit = false;
    bool lu = false;

    // Lieu de la première écriture
    std::string premierLieu;
};

// Structure qui associe un getter à un membre
struct Getter {
    std::string nom;
    std::string membre;
};

int main() {

    // Informations sur tous les membres rencontrés
    std::map<std::string, Membre> membres;

    // Liste des membres dans l'ordre de leur première déclaration
    std::vector<std::string> ordreDeclaration;

    // Liste des getters rencontrés
    std::vector<Getter> getters;

    // Ensemble des getters qui ont été appelés
    std::set<std::string> gettersAppeles;

    // Nombre de lignes commentées
    int ignores = 0;

    // Lecture des lignes jusqu'à la fin de l'entrée
    std::string ligne;

    while (std::getline(std::cin, ligne)) {

        // On utilise stringstream pour découper la ligne
        std::stringstream ss(ligne);

        std::string lieu;
        std::string genre;

        ss >> lieu >> genre;

        // Une ligne commentée est entièrement ignorée
        if (genre == "COMMENTE") {
            ignores++;
            continue;
        }

        // Traitement d'une déclaration
        if (genre == "DECL") {

            std::string nom;
            ss >> nom;

            // On récupère les informations du membre
            Membre& membre = membres[nom];

            // On vérifie si c'est sa première déclaration
            if (!membre.declare) {
                membre.declare = true;

                // On conserve son ordre de déclaration
                ordreDeclaration.push_back(nom);
            }
        }

        // Traitement d'une écriture
        else if (genre == "ECRIT") {

            std::string nom;
            ss >> nom;

            Membre& membre = membres[nom];

            // On conserve uniquement le lieu de la première écriture
            if (!membre.ecrit) {
                membre.premierLieu = lieu;
            }

            membre.ecrit = true;
        }

        // Traitement d'une lecture directe
        else if (genre == "LU") {

            std::string nom;
            ss >> nom;

            Membre& membre = membres[nom];

            membre.lu = true;
        }

        // Traitement d'une déclaration de getter
        else if (genre == "GETTER") {

            Getter getter;

            ss >> getter.nom >> getter.membre;

            // On conserve l'association entre le getter et le membre
            getters.push_back(getter);
        }

        // Traitement d'un appel de getter
        else if (genre == "APPEL") {

            std::string nomGetter;
            ss >> nomGetter;

            // On mémorise le getter appelé
            gettersAppeles.insert(nomGetter);
        }
    }

    // Compteur des membres morts
    int morts = 0;

    // Analyse et affichage des membres déclarés
    for (int i = 0; i < static_cast<int>(ordreDeclaration.size()); i++) {

        std::string nom = ordreDeclaration[i];

        Membre& membre = membres[nom];

        // Si le membre n'a aucune écriture
        if (!membre.ecrit) {

            std::cout << nom << " JAMAIS_ECRIT\n";
        }

        else {

            // On commence par vérifier les lectures directes
            bool vivant = membre.lu;

            // On vérifie ensuite si un getter associé a été appelé
            for (int j = 0; j < static_cast<int>(getters.size()); j++) {

                // Le getter doit correspondre au membre
                if (getters[j].membre == nom) {

                    // On vérifie si ce getter a été appelé
                    if (gettersAppeles.count(getters[j].nom) > 0) {
                        vivant = true;
                    }
                }
            }

            // Affichage du résultat
            if (vivant) {

                std::cout << nom << " VIVANT\n";
            }
            else {

                std::cout << nom << " MORT "
                          << membre.premierLieu << "\n";

                morts++;
            }
        }
    }

    // Affichage des statistiques finales
    std::cout << "MORTS " << morts << "\n";
    std::cout << "IGNORES " << ignores << "\n";

    return 0;
}
