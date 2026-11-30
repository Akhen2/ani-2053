#include <iostream>
#include <string>
#include <vector>
#include <sstream>

// Structure qui représente un composant de sauvegarde
struct Composant
{
    int intervalle;
    int tempsEcoule;
    bool change;
};

// Vérifie si une faute est présente dans la liste
bool contient(const std::vector<std::string>& fautes,
              const std::string& nom)
{
    for (const std::string& faute : fautes)
    {
        if (faute == nom)
        {
            return true;
        }
    }

    return false;
}

// Initialise un composant
Composant creerComposant(int intervalle)
{
    Composant c;

    c.intervalle = intervalle;
    c.tempsEcoule = 0;
    c.change = false;

    return c;
}

// Simule Touch()
void Touch(Composant& c,
           const std::vector<std::string>& fautes)
{
    c.change = true;

    // Faute : Touch remet aussi le temps à zéro
    if (contient(fautes, "DEPUIS_MODIF"))
    {
        c.tempsEcoule = 0;
    }
}

// Simule Tick()
bool Tick(Composant& c,
          int d,
          const std::vector<std::string>& fautes)
{
    // Faute : les valeurs nulles ou négatives sont ignorées
    if (contient(fautes, "ZERO_IGNORE") && d <= 0)
    {
        return false;
    }

    // Comportement normal : ajouter uniquement les valeurs positives
    if (d > 0)
    {
        c.tempsEcoule += d;
    }

    // Faute : les valeurs négatives sont également ajoutées
    else if (d < 0 && contient(fautes, "NEGATIF_COMPTE"))
    {
        c.tempsEcoule += d;
    }

    // Vérification de la condition de sauvegarde
    bool condition = true;

    // Comportement normal : il faut que le document soit modifié
    if (!contient(fautes, "SANS_SALETE"))
    {
        condition = c.change;
    }

    // Faute : comparaison stricte au lieu de supérieure ou égale
    if (contient(fautes, "STRICT"))
    {
        return condition && c.tempsEcoule > c.intervalle;
    }

    return condition && c.tempsEcoule >= c.intervalle;
}

// Simule Saved()
void Saved(Composant& c,
           const std::vector<std::string>& fautes)
{
    // Remettre le drapeau à faux, sauf si la faute est présente
    if (!contient(fautes, "SAVED_GARDE_SALETE"))
    {
        c.change = false;
    }

    // Remettre le temps à zéro, sauf si la faute est présente
    if (!contient(fautes, "SAVED_GARDE_TEMPS"))
    {
        c.tempsEcoule = 0;
    }
}

// Simule Secours()
std::string Secours(const std::string& doc,
                    const std::vector<std::string>& fautes)
{
    // Faute : toujours retourner le même chemin
    if (contient(fautes, "SECOURS_FIXE"))
    {
        return "secours.nkref.auto";
    }

    // Faute : retourner directement le document
    if (contient(fautes, "SECOURS_EST_DOC"))
    {
        return doc;
    }

    // Faute : retourner une chaîne vide si le document est vide
    if (doc.empty() && contient(fautes, "SANS_NOM_VIDE"))
    {
        return "";
    }

    // Comportement normal
    if (doc.empty())
    {
        return "planche-sans-nom.nkref.auto";
    }

    return doc + ".auto";
}

// Teste si aucun appel à Tick ne répond vrai
bool aucunTickVrai(Composant& c,
                   int nombre,
                   int d,
                   const std::vector<std::string>& fautes)
{
    bool resultat = false;

    for (int i = 0; i < nombre; i++)
    {
        if (Tick(c, d, fautes))
        {
            resultat = true;
        }
    }

    return !resultat;
}

// Exécute les neuf tests sur une variante
std::vector<int> executerTests(
    const std::vector<std::string>& fautes)
{
    std::vector<int> echecs;

    // TEST 1
    {
        Composant c = creerComposant(60);

        if (!aucunTickVrai(c, 3600, 1, fautes))
        {
            echecs.push_back(1);
        }
    }

    // TEST 2 et TEST 3 : même composant
    {
        Composant c = creerComposant(60);

        Touch(c, fautes);

        // TEST 2 : les 59 premiers appels ne doivent jamais répondre vrai
        if (!aucunTickVrai(c, 59, 1, fautes))
        {
            echecs.push_back(2);
        }

        // TEST 3 : l'appel suivant doit répondre vrai
        if (!Tick(c, 1, fautes))
        {
            echecs.push_back(3);
        }
    }

    // TEST 4 et TEST 5 : même composant
    {
        Composant c = creerComposant(60);

        Touch(c, fautes);

        // 60 appels à Tick(1)
        for (int i = 0; i < 60; i++)
        {
            Tick(c, 1, fautes);
        }

        // Sauvegarde
        Saved(c, fautes);

        // TEST 4 : les 120 appels suivants ne doivent jamais répondre vrai
        if (!aucunTickVrai(c, 120, 1, fautes))
        {
            echecs.push_back(4);
        }

        // TEST 5 : Touch puis Tick(0) doit répondre vrai
        Touch(c, fautes);

        if (!Tick(c, 0, fautes))
        {
            echecs.push_back(5);
        }
    }

    // TEST 6
    {
        Composant c = creerComposant(10);

        Touch(c, fautes);
        Saved(c, fautes);

        if (!aucunTickVrai(c, 100, 1, fautes))
        {
            echecs.push_back(6);
        }
    }

    // TEST 7
    {
        std::string chemin = "D:/planches/personnages.nkref";

        std::string resultat = Secours(chemin, fautes);

        if (resultat == chemin)
        {
            echecs.push_back(7);
        }
    }

    // TEST 8
    {
        std::string chemin = "D:/planches/personnages.nkref";

        std::string resultat = Secours(chemin, fautes);

        if (resultat.find(chemin) != 0)
        {
            echecs.push_back(8);
        }
    }

    // TEST 9
    {
        std::string resultat = Secours("", fautes);

        if (resultat.empty())
        {
            echecs.push_back(9);
        }
    }

    return echecs;
}

// Programme principal
int main()
{
    std::string ligne;

    int detectes = 0;
    int nonDetectes = 0;

    std::vector<std::string> anglesMorts;

    // Lire les variantes jusqu'à la fin de l'entrée
    while (std::getline(std::cin, ligne))
    {
        if (ligne.empty())
        {
            continue;
        }

        std::stringstream flux(ligne);

        std::string nom;
        std::string mot;

        std::vector<std::string> fautes;

        // Lire le nom de la variante
        flux >> nom;

        // Lire les fautes éventuelles
        while (flux >> mot)
        {
            if (mot != "AUCUN")
            {
                fautes.push_back(mot);
            }
        }

        // Exécuter les neuf tests
        std::vector<int> echecs = executerTests(fautes);

        // Afficher le résultat de la variante
        std::cout << nom;

        if (echecs.empty())
        {
            std::cout << " PASSE\n";

            // Seules les variantes fautives sont comptabilisées
            if (!fautes.empty())
            {
                nonDetectes++;
                anglesMorts.push_back(nom);
            }
        }
        else
        {
            std::cout << " ECHOUE";

            for (int numero : echecs)
            {
                std::cout << " " << numero;
            }

            std::cout << "\n";

            if (!fautes.empty())
            {
                detectes++;
            }
        }
    }

    // Afficher les statistiques
    std::cout << "DETECTES " << detectes << "\n";
    std::cout << "NON_DETECTES " << nonDetectes << "\n";

    // Afficher les variantes qui passent tous les tests malgré leurs fautes
    std::cout << "ANGLE_MORT";

    if (anglesMorts.empty())
    {
        std::cout << " AUCUN";
    }
    else
    {
        for (const std::string& nom : anglesMorts)
        {
            std::cout << " " << nom;
        }
    }

    std::cout << "\n";

    return 0;
}