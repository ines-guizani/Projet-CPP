#include "../header/Menu.h"
#include "../header/GestionResultats.h"
#include <iostream>
#include <limits>
#include <cstdlib>
#include <string>
#include <vector>

static void entete(const std::string& titre) {
    std::cout << "\n-" << titre << "-\n";
}

void chargerJeuDemonstration(GestionResultats& gestion) {
    entete("CHARGEMENT DU JEU DE DEMONSTRATION");
    Enseignant ens1(10, "Mehrez", "Ichrak", "ichrak.mehrez@fst.utm.tn", "12345678");
    gestion.ajouterEnseignant(ens1);
    std::vector<Matiere> matsInfo;
    matsInfo.push_back(Matiere("POO", "POO", 2.0, 10));
    matsInfo.push_back(Matiere("BD", "BD", 1.0, 10));
    GroupeModule gmInfo("GM-INFO", "Info", 3.0, matsInfo);
    std::vector<Matiere> matsMath;
    matsMath.push_back(Matiere("AN", "Analyse", 1.0, 10));
    matsMath.push_back(Matiere("AG", "Algebre", 1.0, 10));
    GroupeModule gmMath("GM-MATH", "Maths", 2.0, matsMath);
    Groupe groupe("G1", "Premiere", "ING", "INF", 1);
    groupe.ajouterModule(gmInfo);
    groupe.ajouterModule(gmMath);
    groupe.ajouterEtudiant(Etudiant(1, "Ben Salah", "Ali", "ali.bensalah@fst.tn", 101));
    groupe.ajouterEtudiant(Etudiant(2, "Trabelsi", "Sara", "sara.trabelsi@fst.tn", 102));
    groupe.ajouterEtudiant(Etudiant(3, "Gharbi", "Mehdi", "mehdi.gharbi@fst.tn", 103));
    gestion.ajouterGroupe(groupe);
    gestion.ajouterNote(Note("POO", 101, 14.0, TypeNote::Examen));
    gestion.ajouterNote(Note("BD", 101, 11.0, TypeNote::Examen));
    gestion.ajouterNote(Note("AN", 101, 12.0, TypeNote::Examen));
    gestion.ajouterNote(Note("AG", 101, 9.0, TypeNote::Examen));
    gestion.ajouterNote(Note("POO", 102, 8.0, TypeNote::Examen));
    gestion.ajouterNote(Note("BD", 102, 10.0, TypeNote::Examen));
    gestion.ajouterNote(Note("AN", 102, 9.0, TypeNote::Examen));
    gestion.ajouterNote(Note("AG", 102, 7.0, TypeNote::Examen));
    gestion.ajouterNote(Note("POO", 103, 17.0, TypeNote::Examen));
    gestion.ajouterNote(Note("BD", 103, 16.0, TypeNote::Examen));
    gestion.ajouterNote(Note("AN", 103, 15.0, TypeNote::Examen));
    gestion.ajouterNote(Note("AG", 103, 18.0, TypeNote::Examen));
    std::cout << "Jeu de demonstration charge..\n"
              <<"Affichez maintenant le PV pour verifier\n";
}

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

static std::string lireTexte(const std::string& invite) {
    std::cout << invite;
    std::string texte;
    if (!std::getline(std::cin, texte)) {
        std::cout << "\nFin des entrees. Au revoir.\n";
        std::exit(0);
    }
    return texte;
}

static void afficherGroupesExistants(GestionResultats& g) {
    const std::vector<Groupe>& liste = g.getGroupes();
    if (liste.empty()) {
        std::cout << "(aucun groupe : creez d'abord un groupe)\n";
        return;
    }
    for (std::size_t i = 0; i < liste.size(); ++i)
        std::cout << " " << liste[i] << "\n";
}

static void afficherPVMenu(GestionResultats& g) {
    entete("AFFICHER LE PV D'UN GROUPE");
    afficherGroupesExistants(g);
    std::string idGroupe = lireTexte("Id du groupe : ");
    const std::vector<Groupe>& liste = g.getGroupes();
    for (std::size_t i = 0; i < liste.size(); ++i) {
        if (liste[i].getIdGroupe() == idGroupe) {
            g.afficherPV(liste[i]);
            return;
        }
    }
    std::cout << "Groupe introuvable.\n";
}

void menuPrincipal() {
    GestionResultats gestion;
    while (true) {
        std::cout << "\nGESTION DES RESULTATS DES ETUDIANTS\n"
                  <<"7/ Charger le jeu de demonstration\n"
                  <<"8/ Afficher le PV d'un groupe\n"
                  <<"0/ Quitter\n";
        int choix = lireEntier("Votre choix : ");
        switch (choix) {
            case 7:
                chargerJeuDemonstration(gestion);
                break;
            case 8:
                afficherPVMenu(gestion);
                break;
            case 0:
                std::cout << "Au revoir\n";
                return;
            default:
                std::cout << "Choix invalide!\n";
        }
    }
}