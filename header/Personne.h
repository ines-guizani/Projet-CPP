#ifndef PERSONNE_H
#define PERSONNE_H

#include <iostream>
#include <string>

class Personne {
protected:
    int id;
    std::string nom;
    std::string prenom;
    std::string mail;

public:
    // Constructeurs
    Personne();
    Personne(int id, const std::string& nom, const std::string& prenom,
             const std::string& mail);

    // Destructeur virtuel
    virtual ~Personne();

    // Accesseurs
    int getId() const;
    const std::string& getNom() const;
    const std::string& getPrenom() const;
    const std::string& getMail() const;

    // Mutateurs (lancent std::invalid_argument si valeur invalide)
    void setId(int id);
    void setNom(const std::string& nom);
    void setPrenom(const std::string& prenom);
    void setMail(const std::string& mail);

    // Affichage polymorphe, utilise par operator<<
    virtual void afficher(std::ostream& os) const;
};

std::ostream& operator<<(std::ostream& os, const Personne& p);

#endif
