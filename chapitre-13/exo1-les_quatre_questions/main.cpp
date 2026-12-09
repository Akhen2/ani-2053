#include <iostream>
#include <string>
#include <vector>

// Structure qui représente un défaut
struct Defaut {
    std::string nom;

    std::string arrive;
    std::string lu;
    std::string ailleurs;
    std::string temoin;

    std::string etage;

    int questions = 0;
    int minutes = 0;
};

// Fonction qui analyse un défaut
void analyserDefaut(Defaut& defaut, int c1, int c2, int c3, int c4) {

    // Question 1 : la valeur arrive-t-elle en bas ?
    defaut.questions = 1;
    defaut.minutes = c1;

    if (defaut.arrive == "NON") {
        defaut.etage = "CHEZ_VOUS";
        return;
    }

    // Question 2 : quelqu'un lit-il cette valeur ?
    defaut.questions = 2;
    defaut.minutes += c2;

    if (defaut.lu == "NON") {
        defaut.etage = "EN_DESSOUS";
        return;
    }

    // Question 3 : est-ce que ça marche ailleurs ?
    defaut.questions = 3;
    defaut.minutes += c3;

    if (defaut.ailleurs == "ECHOUE") {
        defaut.etage = "EN_DESSOUS";
        return;
    }

    // Question 4 : le programme témoin reproduit-il le défaut ?
    defaut.questions = 4;
    defaut.minutes += c4;

    if (defaut.temoin == "REPRODUIT") {
        defaut.etage = "EN_DESSOUS";
    } else {
        defaut.etage = "CHEZ_VOUS";
    }
}

int main() {

    int c1, c2, c3, c4;
    int n;

    // Lecture des coûts des quatre questions
    std::string mot;
    std::cin >> mot >> c1 >> c2 >> c3 >> c4;

    // Lecture du nombre de défauts
    std::cin >> n;

    // Tableau dynamique pour stocker les défauts
    std::vector<Defaut> defauts;

    // Compteurs généraux
    int chezVous = 0;
    int enDessous = 0;
    int totalMinutes = 0;

    // Liste des défauts qui dépassent une heure
    std::vector<std::string> plusUneHeure;

    // Lecture et analyse de chaque défaut
    for (int i = 0; i < n; i++) {

        Defaut defaut;

        // Lecture de toutes les réponses, même celles inutilisées
        std::cin >> defaut.nom;
        std::cin >> mot >> defaut.arrive;
        std::cin >> mot >> defaut.lu;
        std::cin >> mot >> defaut.ailleurs;
        std::cin >> mot >> defaut.temoin;

        // Analyse du défaut
        analyserDefaut(defaut, c1, c2, c3, c4);

        // Affichage du résultat du défaut
        std::cout << defaut.nom << " "
                  << defaut.etage << " "
                  << defaut.questions << " "
                  << defaut.minutes << "\n";

        // Mise à jour des statistiques
        if (defaut.etage == "CHEZ_VOUS") {
            chezVous++;
        } else {
            enDessous++;
        }

        totalMinutes += defaut.minutes;

        // Vérification du dépassement d'une heure
        if (defaut.minutes > 60) {
            plusUneHeure.push_back(defaut.nom);
        }

        // Conservation du défaut
        defauts.push_back(defaut);
    }

    // Affichage des statistiques finales
    std::cout << "CHEZ_VOUS " << chezVous << "\n";
    std::cout << "EN_DESSOUS " << enDessous << "\n";
    std::cout << "MINUTES " << totalMinutes << "\n";

    // Affichage des défauts qui ont coûté plus de 60 minutes
    std::cout << "PLUS_D_UNE_HEURE";

    if (plusUneHeure.empty()) {
        std::cout << " AUCUN";
    } else {
        for (int i = 0; i < static_cast<int>(plusUneHeure.size()); i++) {
            std::cout << " " << plusUneHeure[i];
        }
    }

    std::cout << "\n";

    return 0;
}
