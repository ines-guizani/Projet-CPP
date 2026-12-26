#ifndef GESTIONRESULTATS_H
#define GESTIONRESULTATS_H
#include <string>
#include <vector>
#include "Enseignant.h"
#include "Groupe.h"
#include "Note.h"
#include <iostream>

class GestionResultats
{
private:
    std::vector<Enseignant> enseignants;
    std::vector<Groupe> groupes;
    std::vector<Note> notes;

public:
    GestionResultats();
    GestionResultats(const std::vector<Enseignant> &enseignants,
                     const std::vector<Groupe> &groupes,
                     const std::vector<Note> &notes);
    const std::vector<Enseignant> &getEnseignants() const;
    const std::vector<Groupe> &getGroupes() const;
    const std::vector<Note> &getNotes() const;
    void setEnseignants(const std::vector<Enseignant> &enseignants);
    void setGroupes(const std::vector<Groupe> &groupes);
    void setNotes(const std::vector<Note> &notes);
    void ajouterNote(const Note &note);
    double moyenneMatiere(const std::string &idMatiere, int numInscription) const;
    double moyenneGroupeModule(const GroupeModule &module, int numInscription) const;
    double moyenneGenerale(const Groupe &groupe, int numInscription) const;
    std::string resultat(double moyenne) const;
    std::string mention(double moyenne) const;
    bool aUneNote(const std::string &idMatiere, int numInscription) const;
};
std::ostream &operator<<(std::ostream &os, const GestionResultats &gestionResultats);
#endif
