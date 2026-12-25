#include "../header/Matiere.h"
#include <stdexcept>

Matiere::Matiere()
    : idMatiere(""), nomMatiere(""), coef(1.0), idEnseignant(0) {}

Matiere::Matiere(const std::string& idMatiere, const std::string& nomMatiere,
                 double coef, int idEnseignant) {
    setIdMatiere(idMatiere);
    setNomMatiere(nomMatiere);
    setCoef(coef);
    setIdEnseignant(idEnseignant);
}

std::string Matiere::getIdMatiere() const { return idMatiere; }
std::string Matiere::getNomMatiere() const { return nomMatiere; }
double Matiere::getCoef() const { return coef; }
int Matiere::getIdEnseignant() const { return idEnseignant; }

void Matiere::setIdMatiere(const std::string& idMatiere) {
    if (idMatiere.empty()) {
        throw std::invalid_argument("Matiere::setIdMatiere : idMatiere ne doit pas etre vide");
    }
    this->idMatiere = idMatiere;
}

void Matiere::setNomMatiere(const std::string& nomMatiere) {
    if (nomMatiere.empty()) {
        throw std::invalid_argument("Matiere::setNomMatiere : nomMatiere ne doit pas etre vide");
    }
    this->nomMatiere = nomMatiere;
}

void Matiere::setCoef(double coef) {
    if (coef <= 0.0) {
        throw std::invalid_argument("Matiere::setCoef : coef doit etre strictement positif");
    }
    this->coef = coef;
}

void Matiere::setIdEnseignant(int idEnseignant) {
    if (idEnseignant <= 0) {
        throw std::invalid_argument("Matiere::setIdEnseignant : idEnseignant doit etre > 0");
    }
    this->idEnseignant = idEnseignant;
}

std::ostream& operator<<(std::ostream& os, const Matiere& matiere) {
    os << "Matiere{id=" << matiere.idMatiere
       << ", nom=" << matiere.nomMatiere
       << ", coef=" << matiere.coef
       << ", idEnseignant=" << matiere.idEnseignant
       << "}";
    return os;
}

