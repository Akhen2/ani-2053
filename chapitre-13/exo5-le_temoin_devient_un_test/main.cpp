#include <iostream>
#include <string>
#include <vector>

// Fonction qui vérifie si le retournement horizontal est demandé
bool retournerX(const std::string& flip) {
    return flip == "X" || flip == "XY";
}

// Fonction qui vérifie si le retournement vertical est demandé
bool retournerY(const std::string& flip) {
    return flip == "Y" || flip == "XY";
}

int main() {

    std::string mot;

    int W, H;

    // Lecture des dimensions de la texture
    std::cin >> mot >> W >> H;

    // Création de la texture
    std::vector<std::vector<int>> texture(H, std::vector<int>(W));

    // Lecture des pixels de la texture
    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            std::cin >> texture[y][x];
        }
    }

    // Lecture du nombre de tests
    int k;
    std::cin >> k;

    // Compteurs généraux
    int aveugles = 0;
    int echecs = 0;

    // Traitement de chaque test
    for (int i = 0; i < k; i++) {

        std::string nom;
        std::string flip;

        // Lecture du nom et du type de retournement
        std::cin >> nom >> flip;

        // Création de l'image réellement obtenue
        std::vector<std::vector<int>> image(H, std::vector<int>(W));

        // Lecture de l'image produite par le moteur
        for (int y = 0; y < H; y++) {
            for (int x = 0; x < W; x++) {
                std::cin >> image[y][x];
            }
        }

        // Vérification des retournements demandés
        bool flipX = retournerX(flip);
        bool flipY = retournerY(flip);

        // Variables pour le pixel qui distingue
        bool pixelTrouve = false;

        int pixelX = -1;
        int pixelY = -1;
        int valeurAttendue = 0;

        // Recherche du premier pixel qui distingue
        for (int y = 0; y < H && !pixelTrouve; y++) {

            for (int x = 0; x < W; x++) {

                // Calcul des coordonnées dans la texture originale
                int xSource = x;
                int ySource = y;

                // Application du retournement horizontal
                if (flipX) {
                    xSource = W - 1 - x;
                }

                // Application du retournement vertical
                if (flipY) {
                    ySource = H - 1 - y;
                }

                // Valeur attendue après retournement
                int attendu = texture[ySource][xSource];

                // Valeur originale sans retournement
                int original = texture[y][x];

                // On cherche la première différence
                if (attendu != original) {

                    pixelTrouve = true;

                    pixelX = x;
                    pixelY = y;

                    valeurAttendue = attendu;

                    break;
                }
            }
        }

        // Si aucun pixel ne distingue les images
        if (!pixelTrouve) {

            std::cout << nom << " AVEUGLE\n";

            aveugles++;
        }

        else {

            // Compteur des pixels incorrects
            int differences = 0;

            // Comparaison de toute l'image obtenue avec l'image attendue
            for (int y = 0; y < H; y++) {

                for (int x = 0; x < W; x++) {

                    // Calcul des coordonnées dans la texture
                    int xSource = x;
                    int ySource = y;

                    if (flipX) {
                        xSource = W - 1 - x;
                    }

                    if (flipY) {
                        ySource = H - 1 - y;
                    }

                    // Valeur attendue
                    int attendu = texture[ySource][xSource];

                    // Comparaison avec la valeur obtenue
                    if (image[y][x] != attendu) {
                        differences++;
                    }
                }
            }

            // Affichage du résultat
            if (differences == 0) {

                std::cout << nom << " PIXEL "
                          << pixelX << " "
                          << pixelY << " "
                          << "ATTENDU " << valeurAttendue
                          << " OK\n";
            }
            else {

                std::cout << nom << " PIXEL "
                          << pixelX << " "
                          << pixelY << " "
                          << "ATTENDU " << valeurAttendue
                          << " ECHEC " << differences << "\n";

                echecs++;
            }
        }
    }

    // Affichage des statistiques finales
    std::cout << "AVEUGLES " << aveugles << "\n";
    std::cout << "ECHECS " << echecs << "\n";

    return 0;
}
