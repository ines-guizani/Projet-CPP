#include "../header/Note.h"
#include <stdexcept>

Note::Note()
    : idMatiere(""), numInscription(0), valeur(0.0), type(TypeNote::DS) {}

Note::Note(const std::string& idMatiere, int numInscription,
           double valeur, TypeNote type) {
    // On passe par les mutateurs : la validation (exceptions) est garantie.
    setIdMatiere(idMatiere);
    setNumInscription(numInscription);
    setValeur(valeur);
    setType(type);
}