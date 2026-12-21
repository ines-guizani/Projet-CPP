#include "../header/Etudiant.h"
#include <stdexcept>

Etudiant::Etudiant() : Personne(), numInscription(0) {}

Etudiant::Etudiant(int id, const std::string& nom, const std::string& prenom,
                   const std::string& mail, int numInscription)
    : Personne(id, nom, prenom, mail) {
    setNumInscription(numInscription);
}

int Etudiant::getNumInscription() const { return numInscription; }

void Etudiant::setNumInscription(int newNum) {
    if (newNum <= 0)
        throw std::invalid_argument("Etudiant : numInscription doit etre > 0");
    numInscription = newNum;
}

void Etudiant::afficher(std::ostream& os) const {
    os << "[Etudiant] Num_insc: " << numInscription << " | ";
    Personne::afficher(os);
}

std::ostream& operator<<(std::ostream& os, const Etudiant& e) {
    e.afficher(os);
    return os;
}
