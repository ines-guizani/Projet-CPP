#include "../header/Enseignant.h"
#include <algorithm>
#include <cctype>
#include <stdexcept>

Enseignant::Enseignant() : Personne(), cnss("") {}

Enseignant::Enseignant(int id, const std::string& nom, const std::string& prenom,
                       const std::string& mail, const std::string& cnss)
    : Personne(id, nom, prenom, mail) {
    setCnss(cnss);
}

const std::string& Enseignant::getCnss() const { return cnss; }

void Enseignant::setCnss(const std::string& newCnss) {
    bool tousChiffres = !newCnss.empty() &&
        std::all_of(newCnss.begin(), newCnss.end(),
                    [](unsigned char c) { return std::isdigit(c) != 0; });
    if (!tousChiffres)
        throw std::invalid_argument("Enseignant : le cnss doit etre une chaine de chiffres");
    cnss = newCnss;
}

void Enseignant::afficher(std::ostream& os) const {
    os << "[Enseignant] CNSS: " << cnss << " | ";
    Personne::afficher(os);
}

std::ostream& operator<<(std::ostream& os, const Enseignant& e) {
    e.afficher(os);
    return os;
}