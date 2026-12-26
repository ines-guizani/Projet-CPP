#include "../header/Menu.h"
#include "../header/GestionResultats.h"
#include <iostream>
#include <limits>
#include <cstdlib>
#include <string>
#include <vector>

static int lireEntier(const std::string& invite) {
    int valeur;
    while (true) {
        std::cout << invite;
        if (std::cin >> valeur) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return valeur;
        }
        if (std::cin.eof()) {
            std::cout << "\nFin des entrees.Au revoir\n";
            std::exit(0);
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Saisie invalide : entrez un nombre entier\n";
    }
}

void menuPrincipal() {
    GestionResultats gestion;
    while (true) {
        std::cout << "\nGESTION DES RESULTATS DES ETUDIANTS\n"
                  <<"0/ Quitter\n";
        int choix = lireEntier("Votre choix : ");
        switch (choix) {
            case 0:
                std::cout << "Au revoir\n";
                return;
            default:
                std::cout << "Choix invalide!\n";
        }
    }
}