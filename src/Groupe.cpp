#include "../header/Groupe.h"
#include "../header/Etudiant.h"
#include <stdexcept>


Groupe::Groupe()
    : idGroupe(""), niveau(""), diplome(""), specialite(""),
      numGroupe(1), modules(), etudiants() {}

Groupe::Groupe(const std::string& idGroupe, const std::string& niveau,
               const std::string& diplome, const std::string& specialite,
               int numGroupe) {
    setIdGroupe(idGroupe);
    setNiveau(niveau);
    setDiplome(diplome);
    setSpecialite(specialite);
    setNumGroupe(numGroupe);
}

std::string Groupe::getIdGroupe() const { return idGroupe; }
std::string Groupe::getNiveau() const { return niveau; }
std::string Groupe::getDiplome() const { return diplome; }
std::string Groupe::getSpecialite() const { return specialite; }
int Groupe::getNumGroupe() const { return numGroupe; }
std::vector<GroupeModule> Groupe::getModules() const { return modules; }
std::vector<Etudiant> Groupe::getEtudiants() const { return etudiants; }

void Groupe::setIdGroupe(const std::string& idGroupe) {
    if (idGroupe.empty()) {
        throw std::invalid_argument("Groupe::setIdGroupe : idGroupe ne doit pas etre vide");
    }
    this->idGroupe = idGroupe;
}

void Groupe::setNiveau(const std::string& niveau) {
    if (niveau.empty()) {
        throw std::invalid_argument("Groupe::setNiveau : niveau ne doit pas etre vide");
    }
    this->niveau = niveau;
}

void Groupe::setDiplome(const std::string& diplome) {
    if (diplome.empty()) {
        throw std::invalid_argument("Groupe::setDiplome : diplome ne doit pas etre vide");
    }
    this->diplome = diplome;
}

void Groupe::setSpecialite(const std::string& specialite) {
    if (specialite.empty()) {
        throw std::invalid_argument("Groupe::setSpecialite : specialite ne doit pas etre vide");
    }
    this->specialite = specialite;
}

void Groupe::setNumGroupe(int numGroupe) {
    if (numGroupe < 1) {
        throw std::invalid_argument("Groupe::setNumGroupe : numGroupe doit etre >= 1");
    }
    this->numGroupe = numGroupe;
}

void Groupe::setModules(const std::vector<GroupeModule>& modules) {
    this->modules = modules;
}

void Groupe::setEtudiants(const std::vector<Etudiant>& etudiants) {
    this->etudiants = etudiants;
}

void Groupe::ajouterModule(const GroupeModule& groupeModule) {
    modules.push_back(groupeModule);
}

void Groupe::ajouterEtudiant(const Etudiant& etudiant) {
    etudiants.push_back(etudiant);
}

int Groupe::nombreModules() const {
    return static_cast<int>(modules.size());
}

int Groupe::nombreEtudiants() const {
    return static_cast<int>(etudiants.size());
}

std::ostream& operator<<(std::ostream& os, const Groupe& groupe) {
    os << "Groupe{id=" << groupe.idGroupe
       << ", niveau=" << groupe.niveau
       << ", diplome=" << groupe.diplome
       << ", specialite=" << groupe.specialite
       << ", numGroupe=" << groupe.numGroupe
       << ", nbModules=" << groupe.modules.size()
       << ", nbEtudiants=" << groupe.etudiants.size()
       << "}";
    return os;
}
