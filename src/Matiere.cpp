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

