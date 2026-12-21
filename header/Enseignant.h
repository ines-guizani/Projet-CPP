#ifndef ENSEIGNANT_H
#define ENSEIGNANT_H
#include "Personne.h"

class Etudiant : public Personne {
private:
    int numInscription;

public:
    Etudiant();
    Etudiant(int id, const std::string& nom, const std::string& prenom,
             const std::string& mail, int numInscription);

    int getNumInscription() const;
    void setNumInscription(int numInscription);

    void afficher(std::ostream& os) const override;
};

std::ostream& operator<<(std::ostream& os, const Etudiant& e);

#endif
