#ifndef ENSEIGNANT_H
#define ENSEIGNANT_H

#include "Personne.h"

class Enseignant : public Personne {
private:
    std::string cnss;

public:
    Enseignant();

    Enseignant(int id, const std::string& nom,
               const std::string& prenom,
               const std::string& mail,
               const std::string& cnss);

    const std::string& getCnss() const;
    void setCnss(const std::string& cnss);

    void afficher(std::ostream& os) const override;
};

std::ostream& operator<<(std::ostream& os, const Enseignant& e);

#endif