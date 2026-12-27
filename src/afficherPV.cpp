#include "../header/GestionResultats.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

static std::string deuxDecimales(double v) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << v;
    return oss.str();
}

void GestionResultats::afficherPV(const Groupe& groupe) const {
    std::vector<GroupeModule> mods = groupe.getModules();
    std::vector<Etudiant> etuds = groupe.getEtudiants();
    std::cout << std::endl;
    std::cout << "  LES RESULTATS\n";
    std::cout << "  Groupe " << groupe.getIdGroupe()
              << " - " << groupe.getNiveau()
              << " " << groupe.getDiplome()
              << " " << groupe.getSpecialite()
              << " - Groupe " << groupe.getNumGroupe() << "\n";
    std::cout << std::endl;
    std::cout << std::left
              << std::setw(9)  << "Num_insc"
              << std::setw(13) << "Nom"
              << std::setw(13) << "Prenom";
    for (std::size_t j = 0; j < mods.size(); ++j) {
        std::vector<Matiere> mats = mods[j].getMatieres();
        for (std::size_t k = 0; k < mats.size(); ++k) {
            std::ostringstream titre;
            titre << mats[k].getNomMatiere() << " ("
                  << mats[k].getCoef() << ")";
            std::cout << std::setw(14) << titre.str();
        }
        std::ostringstream titreGM;
        titreGM << "MoyGM " << mods[j].getNomGM()
                << " (" << mods[j].getCoefGM() << ")";
        std::cout << std::setw(18) << titreGM.str();
    }
    std::cout << std::setw(9)  << "Moyenne"
              << std::setw(10) << "Resultat"
              << "Mention" << "\n";
    std::cout << std::endl;
    for (std::size_t i = 0; i < etuds.size(); ++i) {
        int num = etuds[i].getNumInscription();
        std::cout << std::left
                  << std::setw(9)  << num
                  << std::setw(13) << etuds[i].getNom()
                  << std::setw(13) << etuds[i].getPrenom();
        for (std::size_t j = 0; j < mods.size(); ++j) {
            std::vector<Matiere> mats = mods[j].getMatieres();
            for (std::size_t k = 0; k < mats.size(); ++k) {
                if (aUneNote(mats[k].getIdMatiere(), num))
                    std::cout << std::setw(14)
                              << deuxDecimales(moyenneMatiere(mats[k].getIdMatiere(), num));
                else
                    std::cout << std::setw(14) << "ABS";
            }
            std::cout << std::setw(18)
                      << deuxDecimales(moyenneGroupeModule(mods[j], num));
        }
        double moy = moyenneGenerale(groupe, num);
        std::cout << std::setw(9)  << deuxDecimales(moy)
                  << std::setw(10) << resultat(moy)
                  << mention(moy) << "\n";
    }
    std::cout << std::endl;
}