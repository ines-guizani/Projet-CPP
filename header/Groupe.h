#ifndef GROUPE_H
#define GROUPE_H

// Groupe.h

#include <string>
#include <vector>
#include <iostream>
#include "GroupeModule.h"
#include "Etudiant.h"

class Groupe {
private:
    std::string idGroupe;
    std::string niveau;
    std::string diplome;
    std::string specialite;
    int numGroupe;
    std::vector<GroupeModule> modules;
    std::vector<Etudiant> etudiants;

public:
    Groupe();
    Groupe(const std::string& idGroupe, const std::string& niveau,
           const std::string& diplome, const std::string& specialite,
           int numGroupe);

    std::string getIdGroupe() const;
    std::string getNiveau() const;
    std::string getDiplome() const;
    std::string getSpecialite() const;
    int getNumGroupe() const;
    std::vector<GroupeModule> getModules() const;
    std::vector<Etudiant> getEtudiants() const;

    void setIdGroupe(const std::string& idGroupe);
    void setNiveau(const std::string& niveau);
    void setDiplome(const std::string& diplome);
    void setSpecialite(const std::string& specialite);
    void setNumGroupe(int numGroupe);
    void setModules(const std::vector<GroupeModule>& modules);
    void setEtudiants(const std::vector<Etudiant>& etudiants);

    void ajouterModule(const GroupeModule& groupeModule);
    void ajouterEtudiant(const Etudiant& etudiant);
    int nombreModules() const;
    int nombreEtudiants() const;

    friend std::ostream& operator<<(std::ostream& os, const Groupe& groupe);
};

#endif
