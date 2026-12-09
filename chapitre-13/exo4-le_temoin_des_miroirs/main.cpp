#include <iostream>
#include <string>
#include <vector>

// Structure qui représente un sprite
struct Sprite {
    std::string nom;

    int x;
    int y;
    int w;
    int h;

    int fx;
    int fy;

    // Coordonnées attendues par le témoin
    int u0Temoin;
    int v0Temoin;
    int u1Temoin;
    int v1Temoin;

    // Coordonnées données par le moteur
    int u0Moteur;
    int v0Moteur;
    int u1Moteur;
    int v1Moteur;

    std::string verdict;
};

// Fonction qui calcule les coordonnées du sprite
void calculerCoordonnees(Sprite& sprite, bool correction) {

    // Coordonnées de départ sans retournement
    sprite.u0Temoin = sprite.x;
    sprite.v0Temoin = sprite.y;

    sprite.u1Temoin = sprite.x + sprite.w;
    sprite.v1Temoin = sprite.y + sprite.h;

    // Application du retournement horizontal pour le témoin
    if (sprite.fx == 1) {
        sprite.u0Temoin = sprite.x + sprite.w;
        sprite.u1Temoin = sprite.x;
    }

    // Application du retournement vertical pour le témoin
    if (sprite.fy == 1) {
        sprite.v0Temoin = sprite.y + sprite.h;
        sprite.v1Temoin = sprite.y;
    }

    // Le moteur calcule ses propres coordonnées
    if (correction) {

        // Le moteur possède la correction
        sprite.u0Moteur = sprite.u0Temoin;
        sprite.v0Moteur = sprite.v0Temoin;

        sprite.u1Moteur = sprite.u1Temoin;
        sprite.v1Moteur = sprite.v1Temoin;

    } else {

        // Le moteur ignore les retournements
        sprite.u0Moteur = sprite.x;
        sprite.v0Moteur = sprite.y;

        sprite.u1Moteur = sprite.x + sprite.w;
        sprite.v1Moteur = sprite.y + sprite.h;
    }

    // Si aucun retournement n'est demandé
    if (sprite.fx == 0 && sprite.fy == 0) {

        sprite.verdict = "AVEUGLE";
    }

    // Sinon, on compare les coordonnées du moteur et du témoin
    else if (
        sprite.u0Moteur == sprite.u0Temoin &&
        sprite.v0Moteur == sprite.v0Temoin &&
        sprite.u1Moteur == sprite.u1Temoin &&
        sprite.v1Moteur == sprite.v1Temoin
    ) {

        sprite.verdict = "OK";
    }
    else {

        sprite.verdict = "ECHEC";
    }
}

int main() {

    std::string mot;
    std::string mode;

    int n;

    // Lecture du mode du moteur
    std::cin >> mot >> mode;

    // Vérification de la présence de la correction
    bool correction = (mode == "AVEC_CORRECTION");

    // Lecture du nombre de sprites
    std::cin >> n;

    // Tableau dynamique des sprites
    std::vector<Sprite> sprites;

    // Compteurs des résultats
    int echecs = 0;
    int aveugles = 0;

    // Lecture et traitement des sprites
    for (int i = 0; i < n; i++) {

        Sprite sprite;

        // Lecture des informations du sprite
        std::cin >> sprite.nom
                 >> sprite.x
                 >> sprite.y
                 >> sprite.w
                 >> sprite.h
                 >> sprite.fx
                 >> sprite.fy;

        // Calcul des coordonnées et du verdict
        calculerCoordonnees(sprite, correction);

        // Affichage des coordonnées données par le moteur
        std::cout << sprite.nom << " "
                  << sprite.u0Moteur << " "
                  << sprite.v0Moteur << " "
                  << sprite.u1Moteur << " "
                  << sprite.v1Moteur << " "
                  << sprite.verdict << "\n";

        // Mise à jour des compteurs
        if (sprite.verdict == "ECHEC") {
            echecs++;
        }
        else if (sprite.verdict == "AVEUGLE") {
            aveugles++;
        }

        // Conservation du sprite
        sprites.push_back(sprite);
    }

    // Affichage des statistiques finales
    std::cout << "ECHECS " << echecs << "\n";
    std::cout << "AVEUGLES " << aveugles << "\n";

    // Le défaut est prouvé s'il existe au moins un échec
    if (echecs > 0) {
        std::cout << "DEFAUT_PROUVE OUI\n";
    }
    else {
        std::cout << "DEFAUT_PROUVE NON\n";
    }

    return 0;
}
