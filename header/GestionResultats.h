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
    double moyenneMatiere(const std::string &idMatiere, int numInscription) const;
    double moyenneGroupeModule(const GroupeModule &module, int numInscription) const;
    double moyenneGenerale(const Groupe &groupe, int numInscription) const;
    std::string resultat(double moyenne) const;
    std::string mention(double moyenne) const;
    bool aUneNote(const std::string &idMatiere, int numInscription) const;

    bool enseignantExiste(int id) const;
    bool ajouterEnseignant(const Enseignant& e);
    bool groupeExiste(const std::string& idGroupe) const;
    bool ajouterGroupe(const Groupe& g);
    bool numInscriptionExiste(int numInscription) const;
    bool matiereExiste(const std::string& idMatiere) const;
    bool ajouterNote(const Note& n);

    void afficherPV(const Groupe& groupe) const;

    bool supprimerEnseignant(int id);
    bool modifierEnseignant(int id, const std::string& nom,
                            const std::string& prenom, const std::string& mail);
                            
    bool supprimerGroupe(const std::string& idGroupe);
    bool modifierGroupe(const std::string& idGroupe, const std::string& niveau,
                        const std::string& diplome, const std::string& specialite,
                        int numGroupe);
    
                        bool ajouterEtudiant(const std::string& idGroupe, const Etudiant& e);
    bool supprimerEtudiant(int numInscription);
    bool modifierEtudiant(int numInscription, const std::string& nom,
                          const std::string& prenom, const std::string& mail);

    bool gmExiste(const std::string& idGM) const;
    bool ajouterGroupeModule(const std::string& idGroupe, const GroupeModule& gm);
    bool modifierGroupeModule(const std::string& idGM, 
                              const std::string& nomGM,double coefGM);
    bool ajouterMatiere(const std::string& idGroupe, const std::string& idGM,
                        const Matiere& m);
    bool matiereADesNotes(const std::string& idMatiere) const;
    bool supprimerMatiere(const std::string& idMatiere);
    bool modifierMatiere(const std::string& idMatiere, const std::string& nomMatiere,
                         double coef);
    bool supprimerNote(const std::string& idMatiere, int numInscription,
                       TypeNote type);
    bool modifierNote(const std::string& idMatiere, int numInscription,
                      TypeNote type, double nouvelleValeur);
    bool supprimerGroupeModule(const std::string& idGM);
};
std::ostream &operator<<(std::ostream &os, const GestionResultats &gestionResultats);
#endif
