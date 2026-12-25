#include "../header/GroupeModule.h"
#include <stdexcept>

GroupeModule::GroupeModule()
    : idGM(""), nomGM(""), coefGM(1.0), matieres() {}

GroupeModule::GroupeModule(const std::string& idGM, const std::string& nomGM,
                           double coefGM, const std::vector<Matiere>& matieres) {
    setIdGM(idGM);
    setNomGM(nomGM);
    setCoefGM(coefGM);
    setMatieres(matieres);
}

std::string GroupeModule::getIdGM() const { return idGM; }
std::string GroupeModule::getNomGM() const { return nomGM; }
double GroupeModule::getCoefGM() const { return coefGM; }
std::vector<Matiere> GroupeModule::getMatieres() const { return matieres; }

void GroupeModule::setIdGM(const std::string& idGM) {
    if (idGM.empty()) {
        throw std::invalid_argument("GroupeModule::setIdGM : idGM ne doit pas etre vide");
    }
    this->idGM = idGM;
}

void GroupeModule::setNomGM(const std::string& nomGM) {
    if (nomGM.empty()) {
        throw std::invalid_argument("GroupeModule::setNomGM : nomGM ne doit pas etre vide");
    }
    this->nomGM = nomGM;
}

void GroupeModule::setCoefGM(double coefGM) {
    if (coefGM <= 0.0) {
        throw std::invalid_argument("GroupeModule::setCoefGM : coefGM doit etre strictement positif");
    }
    this->coefGM = coefGM;
}

void GroupeModule::setMatieres(const std::vector<Matiere>& matieres) {
    if (matieres.empty()) {
        throw std::invalid_argument("GroupeModule::setMatieres : au moins une matiere est requise");
    }
    this->matieres = matieres;
}

void GroupeModule::ajouterMatiere(const Matiere& matiere) {
    matieres.push_back(matiere);
}

int GroupeModule::nombreMatieres() const {
    return static_cast<int>(matieres.size());
}

std::ostream& operator<<(std::ostream& os, const GroupeModule& groupeModule) {
    os << "GroupeModule{id=" << groupeModule.idGM
       << ", nom=" << groupeModule.nomGM
       << ", coefGM=" << groupeModule.coefGM
       << ", matieres=[";
    for (std::size_t i = 0; i < groupeModule.matieres.size(); ++i) {
        if (i > 0) {
            os << "; ";
        }
        os << groupeModule.matieres[i];
    }
    os << "]}";
    return os;
}
