#ifndef GESTIONRESULTATS_H
#define GESTIONRESULTATS_H
#include<string>
#include<vector>
#include"Enseignant.h"
#include"Groupe.h"
#include"Note.h"

class GestionResultats {
private:
    std::vector<Enseignant> enseignants;
    std::vector<Groupe> groupes;
    std::vector<Note> notes;
public:
    GestionResultats();
    const std::vector<Note>& getNotes() const;
    void ajouterNote(const Note& note);
    double moyenneMatiere(const std::string& idMatiere,int numInscription) const;
    double moyenneGroupeModule(const GroupeModule& module, int numInscription) const;
double moyenneGenerale(const Groupe& groupe, int numInscription) const;
    std::string resultat(double moyenne) const;
    std::string mention(double moyenne) const;
    bool aUneNote(const std::string& idMatiere, int numInscription) const;
};
#endif
