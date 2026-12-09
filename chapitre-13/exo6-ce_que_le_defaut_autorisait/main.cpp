#include <iostream>
#include <string>
#include <vector>

// Structure qui représente un objet
struct Objet {
    std::string nom;
    std::string genre;

    long long x;
    long long y;

    // Coordonnées réellement données au moteur
    long long donneX;
    long long donneY;

    // Position que l'objet devrait avoir
    long long vouluX;
    long long vouluY;

    // Position dessinée avant la correction
    long long avantX;
    long long avantY;

    // Position dessinée après la correction
    long long apresX;
    long long apresY;

    std::string statut;
};

// Fonction qui applique la projection de la caméra
void projeter(
    long long x,
    long long y,
    long long cx,
    long long cy,
    long long zoom,
    long long largeur,
    long long hauteur,
    long long& resultatX,
    long long& resultatY
) {

    // Projection horizontale
    resultatX = (x - cx) * zoom + largeur / 2;

    // Projection verticale
    resultatY = (y - cy) * zoom + hauteur / 2;
}

// Fonction qui vérifie si une position est correcte
bool estCorrect(
    long long pixelX,
    long long pixelY,
    long long vouluX,
    long long vouluY
) {

    // Les deux coordonnées doivent être correctes
    return pixelX == vouluX && pixelY == vouluY;
}

int main() {

    std::string mot;

    long long W, H;
    long long cx, cy, zoom;

    int n;

    // Lecture de la taille de la fenêtre
    std::cin >> mot >> W >> H;

    // Lecture des informations de la caméra
    std::cin >> mot >> cx >> cy >> mot >> zoom;

    // Lecture du nombre d'objets
    std::cin >> n;

    // Tableau dynamique des objets
    std::vector<Objet> objets;

    // Compteurs des différents statuts
    int repares = 0;
    int casses = 0;
    int intacts = 0;

    // Traitement de chaque objet
    for (int i = 0; i < n; i++) {

        Objet objet;

        // Lecture des informations de l'objet
        std::cin >> objet.nom
                 >> objet.genre
                 >> objet.x
                 >> objet.y;

        // Détermination des coordonnées données au moteur
        if (objet.genre == "MONDE") {

            // L'appelant donne directement les coordonnées du monde
            objet.donneX = objet.x;
            objet.donneY = objet.y;

            // La position voulue est la projection du point
            projeter(
                objet.x, objet.y,
                cx, cy, zoom,
                W, H,
                objet.vouluX, objet.vouluY
            );
        }

        else if (objet.genre == "MAIN") {

            // L'appelant a déjà effectué la projection
            projeter(
                objet.x, objet.y,
                cx, cy, zoom,
                W, H,
                objet.donneX, objet.donneY
            );

            // La position voulue est cette première projection
            objet.vouluX = objet.donneX;
            objet.vouluY = objet.donneY;
        }

        else if (objet.genre == "ECRAN") {

            // L'appelant donne directement un pixel écran
            objet.donneX = objet.x;
            objet.donneY = objet.y;

            // La position voulue est le pixel donné
            objet.vouluX = objet.x;
            objet.vouluY = objet.y;
        }

        // AVANT : le moteur ignore la caméra
        objet.avantX = objet.donneX;
        objet.avantY = objet.donneY;

        // APRES : le moteur applique la projection
        projeter(
            objet.donneX, objet.donneY,
            cx, cy, zoom,
            W, H,
            objet.apresX, objet.apresY
        );

        // Vérification de la position avant correction
        bool correctAvant = estCorrect(
            objet.avantX,
            objet.avantY,
            objet.vouluX,
            objet.vouluY
        );

        // Vérification de la position après correction
        bool correctApres = estCorrect(
            objet.apresX,
            objet.apresY,
            objet.vouluX,
            objet.vouluY
        );

        // Détermination du statut
        if (!correctAvant && correctApres) {

            objet.statut = "REPARE";
            repares++;
        }

        else if (correctAvant && !correctApres) {

            objet.statut = "CASSE";
            casses++;
        }

        else {

            objet.statut = "INTACT";
            intacts++;
        }

        // Affichage du résultat de l'objet
        std::cout << objet.nom
                  << " AVANT " << objet.avantX
                  << " " << objet.avantY
                  << " APRES " << objet.apresX
                  << " " << objet.apresY
                  << " " << objet.statut << "\n";

        // Conservation de l'objet
        objets.push_back(objet);
    }

    // Affichage des statistiques finales
    std::cout << "REPARES " << repares << "\n";
    std::cout << "CASSES " << casses << "\n";
    std::cout << "INTACTS " << intacts << "\n";

    return 0;
}
