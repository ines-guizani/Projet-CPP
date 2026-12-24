#include "../header/Note.h"
#include <stdexcept>

std::string typeNoteEnTexte(TypeNote type) {
    switch (type) {
        case TypeNote::DS:     return "DS";
        case TypeNote::TP:     return "TP";
        case TypeNote::Examen: return "Examen";
    }
    return "Inconnu";
}

double coefTypeNote(TypeNote type) {
    switch (type) {
        case TypeNote::DS:     return COEF_NOTE_DS;
        case TypeNote::TP:     return COEF_NOTE_TP;
        case TypeNote::Examen: return COEF_NOTE_EXAMEN;
    }
    return 0.0;
}

Note::Note()
    : idMatiere(""), numInscription(0), valeur(0.0), type(TypeNote::DS) {}

Note::Note(const std::string& idMatiere, int numInscription,
           double valeur, TypeNote type) {
    setIdMatiere(idMatiere);
    setNumInscription(numInscription);
    setValeur(valeur);
    setType(type);
}

std::string Note::getIdMatiere() const { return idMatiere; }
int Note::getNumInscription() const { return numInscription; }
double Note::getValeur() const { return valeur; }
TypeNote Note::getType() const { return type; }

void Note::setIdMatiere(const std::string& idMatiere) {
    if (idMatiere.empty()) {
        throw std::invalid_argument("Note::setIdMatiere : idMatiere ne doit pas etre vide");
    }
    this->idMatiere = idMatiere;
}

void Note::setNumInscription(int numInscription) {
    if (numInscription <= 0) {
        throw std::invalid_argument("Note::setNumInscription : numInscription doit etre > 0");
    }
    this->numInscription = numInscription;
}

void Note::setValeur(double valeur) {
    if (valeur < 0.0 || valeur > 20.0) {
        throw std::invalid_argument("Note::setValeur : la valeur doit etre comprise entre 0 et 20");
    }
    this->valeur = valeur;
}

void Note::setType(TypeNote type) {
    this->type = type;
}

std::ostream& operator<<(std::ostream& os, const Note& note) {
    os << "Note{matiere=" << note.idMatiere
       << ", inscription=" << note.numInscription
       << ", valeur=" << note.valeur
       << ", type=" << typeNoteEnTexte(note.type)
       << "}";
    return os;
}
