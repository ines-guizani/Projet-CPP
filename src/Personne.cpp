#include "../header/Personne.h"
#include <stdexcept>

Personne::Personne() : id(0), nom(""), prenom(""), mail("") {}

Personne::Personne(int id, const std::string& nom, const std::string& prenom,
                   const std::string& mail) {
    setId(id);
    setNom(nom);
    setPrenom(prenom);
    setMail(mail);
}

Personne::~Personne() {}

int Personne::getId() const { return id; }
const std::string& Personne::getNom() const { return nom; }
const std::string& Personne::getPrenom() const { return prenom; }
const std::string& Personne::getMail() const { return mail; }

void Personne::setId(int newId) {
    if (newId <= 0)
        throw std::invalid_argument("Personne : l'id doit etre > 0");
    id = newId;
}

void Personne::setNom(const std::string& newNom) {
    if (newNom.empty())
        throw std::invalid_argument("Personne : le nom ne doit pas etre vide");
    nom = newNom;
}

void Personne::setPrenom(const std::string& newPrenom) {
    if (newPrenom.empty())
        throw std::invalid_argument("Personne : le prenom ne doit pas etre vide");
    prenom = newPrenom;
}

void Personne::setMail(const std::string& newMail) {
    if (newMail.find('@') == std::string::npos)
        throw std::invalid_argument("Personne : le mail doit contenir un '@'");
    mail = newMail;
}

void Personne::afficher(std::ostream& os) const {
    os << "Id: " << id << " | " << nom << " " << prenom << " | " << mail;
}

std::ostream& operator<<(std::ostream& os, const Personne& p) {
    p.afficher(os);
    return os;
}