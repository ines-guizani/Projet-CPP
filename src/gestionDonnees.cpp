#include "../header/GestionResultats.h"

static void supprimerNotesMatiere(std::vector<Note>& notes, const std::string& idMatiere) {
    for (std::size_t i = 0; i < notes.size(); ) {
        if (notes[i].getIdMatiere() == idMatiere)
            notes.erase(notes.begin() + i);
        else
            ++i;
    }
}

static void supprimerNotesEtudiant(std::vector<Note>& notes, int numInscription) {
    for (std::size_t i = 0; i < notes.size(); ) {
        if (notes[i].getNumInscription() == numInscription)
            notes.erase(notes.begin() + i);
        else
            ++i;
    }
}

bool GestionResultats::enseignantExiste(int id) const {
    for (std::size_t i = 0; i < enseignants.size(); ++i)
        if (enseignants[i].getId() == id)
            return true;
    return false;
}

bool GestionResultats::ajouterEnseignant(const Enseignant& e) {
    if (enseignantExiste(e.getId()))
        return false;
    enseignants.push_back(e);
    return true;
}

bool GestionResultats::groupeExiste(const std::string& idGroupe) const {
    for (std::size_t i = 0; i < groupes.size(); ++i)
        if (groupes[i].getIdGroupe() == idGroupe)
            return true;
    return false;
}

bool GestionResultats::ajouterGroupe(const Groupe& g) {
    if (groupeExiste(g.getIdGroupe()))
        return false;
    groupes.push_back(g);
    return true;
}

bool GestionResultats::numInscriptionExiste(int numInscription) const {
    for (std::size_t i = 0; i < groupes.size(); ++i) {
        std::vector<Etudiant> etuds = groupes[i].getEtudiants();
        for (std::size_t j = 0; j < etuds.size(); ++j)
            if (etuds[j].getNumInscription() == numInscription)
                return true;
    }
    return false;
}

bool GestionResultats::matiereExiste(const std::string& idMatiere) const {
    for (std::size_t i = 0; i < groupes.size(); ++i) {
        std::vector<GroupeModule> mods = groupes[i].getModules();
        for (std::size_t j = 0; j < mods.size(); ++j) {
            std::vector<Matiere> mats = mods[j].getMatieres();
            for (std::size_t k = 0; k < mats.size(); ++k)
                if (mats[k].getIdMatiere() == idMatiere)
                    return true;
        }
    }
    return false;
}

bool GestionResultats::ajouterNote(const Note& n) {
    if (!matiereExiste(n.getIdMatiere()))
        return false;
    if (!numInscriptionExiste(n.getNumInscription()))
        return false;
    for (std::size_t i = 0; i < notes.size(); ++i)
        if (notes[i].getIdMatiere() == n.getIdMatiere() &&
            notes[i].getNumInscription() == n.getNumInscription() &&
            notes[i].getType() == n.getType())
            return false;
    notes.push_back(n);
    return true;
}

bool GestionResultats::supprimerEnseignant(int id) {
    for (std::size_t i = 0; i < groupes.size(); ++i) {
        std::vector<GroupeModule> mods = groupes[i].getModules();
        for (std::size_t j = 0; j < mods.size(); ++j) {
            std::vector<Matiere> mats = mods[j].getMatieres();
            for (std::size_t k = 0; k < mats.size(); ++k)
                if (mats[k].getIdEnseignant() == id)
                    return false;
        }
    }
    for (std::size_t i = 0; i < enseignants.size(); ++i) {
        if (enseignants[i].getId() == id) {
            enseignants.erase(enseignants.begin() + i);
            return true;
        }
    }
    return false;
}

bool GestionResultats::modifierEnseignant(int id, const std::string& nom,const std::string& prenom,const std::string& mail) {
    for (std::size_t i = 0; i < enseignants.size(); ++i) {
        if (enseignants[i].getId() == id) {
            enseignants[i].setNom(nom);
            enseignants[i].setPrenom(prenom);
            enseignants[i].setMail(mail);
            return true;
        }
    }
    return false;
}



bool GestionResultats::supprimerGroupe(const std::string& idGroupe) {
    for (std::size_t i = 0; i < groupes.size(); ++i) {
        if (groupes[i].getIdGroupe() == idGroupe) {
            std::vector<Etudiant> etuds = groupes[i].getEtudiants();
            for (std::size_t j = 0; j < etuds.size(); ++j)
                supprimerNotesEtudiant(notes, etuds[j].getNumInscription());
            groupes.erase(groupes.begin() + i);
            return true;
        }
    }
    return false;
}

bool GestionResultats::modifierGroupe(const std::string& idGroupe,const std::string& niveau,const std::string& diplome,const std::string& specialite,int numGroupe) {
    for (std::size_t i = 0; i < groupes.size(); ++i) {
        if (groupes[i].getIdGroupe() == idGroupe) {
            groupes[i].setNiveau(niveau);
            groupes[i].setDiplome(diplome);
            groupes[i].setSpecialite(specialite);
            groupes[i].setNumGroupe(numGroupe);
            return true;
        }
    }
    return false;
}

bool GestionResultats::ajouterEtudiant(const std::string& idGroupe, const Etudiant& e) {
    if (enseignantExiste(e.getId()))
        return false;
    for (std::size_t i = 0; i < groupes.size(); ++i) {
        std::vector<Etudiant> etuds = groupes[i].getEtudiants();
        for (std::size_t j = 0; j < etuds.size(); ++j)
            if (etuds[j].getId() == e.getId())
                return false;
    }
    if (numInscriptionExiste(e.getNumInscription()))
        return false;
    for (std::size_t i = 0; i < groupes.size(); ++i) {
        if (groupes[i].getIdGroupe() == idGroupe) {
            groupes[i].ajouterEtudiant(e);
            return true;
        }
    }
    return false;
}

bool GestionResultats::supprimerEtudiant(int numInscription) {
    for (std::size_t i = 0; i < groupes.size(); ++i) {
        std::vector<Etudiant> etuds = groupes[i].getEtudiants();
        for (std::size_t j = 0; j < etuds.size(); ++j) {
            if (etuds[j].getNumInscription() == numInscription) {
                supprimerNotesEtudiant(notes, numInscription);
                etuds.erase(etuds.begin() + j);
                groupes[i].setEtudiants(etuds);
                return true;
            }
        }
    }
    return false;
}

bool GestionResultats::modifierEtudiant(int numInscription, const std::string& nom,const std::string& prenom,const std::string& mail) {
    for (std::size_t i = 0; i < groupes.size(); ++i) {
        std::vector<Etudiant> etuds = groupes[i].getEtudiants();
        bool trouve = false;
        for (std::size_t j = 0; j < etuds.size(); ++j) {
            if (etuds[j].getNumInscription() == numInscription) {
                etuds[j].setNom(nom);
                etuds[j].setPrenom(prenom);
                etuds[j].setMail(mail);
                trouve = true;
            }
        }
        if (trouve) {
            groupes[i].setEtudiants(etuds);
            return true;
        }
    }
    return false;
}

bool GestionResultats::gmExiste(const std::string& idGM) const {
    for (std::size_t i = 0; i < groupes.size(); ++i) {
        std::vector<GroupeModule> mods = groupes[i].getModules();
        for (std::size_t j = 0; j < mods.size(); ++j)
            if (mods[j].getIdGM() == idGM)
                return true;
    }
    return false;
}

bool GestionResultats::ajouterGroupeModule(const std::string& idGroupe,const GroupeModule& gm) {
    if (gmExiste(gm.getIdGM()))
        return false;
    std::vector<Matiere> mats = gm.getMatieres();
    for (std::size_t k = 0; k < mats.size(); ++k)
        if (matiereExiste(mats[k].getIdMatiere()))
            return false;
    for (std::size_t i = 0; i < groupes.size(); ++i) {
        if (groupes[i].getIdGroupe() == idGroupe) {
            groupes[i].ajouterModule(gm);
            return true;
        }
    }
    return false;
}

bool GestionResultats::modifierGroupeModule(const std::string& idGM,const std::string& nomGM,double coefGM) {
    for (std::size_t i = 0; i < groupes.size(); ++i) {
        std::vector<GroupeModule> mods = groupes[i].getModules();
        bool trouve = false;
        for (std::size_t j = 0; j < mods.size(); ++j) {
            if (mods[j].getIdGM() == idGM) {
                mods[j].setNomGM(nomGM);
                mods[j].setCoefGM(coefGM);
                trouve = true;
            }
        }
        if (trouve) {
            groupes[i].setModules(mods);
            return true;
        }
    }
    return false;
}

bool GestionResultats::ajouterMatiere(const std::string& idGroupe,const std::string& idGM,const Matiere& m) {
    if (matiereExiste(m.getIdMatiere()))
        return false;
    if (!enseignantExiste(m.getIdEnseignant()))
        return false;
    for (std::size_t i = 0; i < groupes.size(); ++i) {
        if (groupes[i].getIdGroupe() != idGroupe)
            continue;
        std::vector<GroupeModule> mods = groupes[i].getModules();
        for (std::size_t j = 0; j < mods.size(); ++j) {
            if (mods[j].getIdGM() == idGM) {
                mods[j].ajouterMatiere(m);
                groupes[i].setModules(mods);
                return true;
            }
        }
        return false;
    }
    return false;
}

bool GestionResultats::matiereADesNotes(const std::string& idMatiere) const {
    for (std::size_t i = 0; i < notes.size(); ++i)
        if (notes[i].getIdMatiere() == idMatiere)
            return true;
    return false;
}

bool GestionResultats::supprimerMatiere(const std::string& idMatiere) {
    for (std::size_t i = 0; i < groupes.size(); ++i) {
        std::vector<GroupeModule> mods = groupes[i].getModules();
        for (std::size_t j = 0; j < mods.size(); ++j) {
            std::vector<Matiere> mats = mods[j].getMatieres();
            for (std::size_t k = 0; k < mats.size(); ++k) {
                if (mats[k].getIdMatiere() == idMatiere) {
                    if (mats.size() == 1)
                        return false;
                    supprimerNotesMatiere(notes, idMatiere);
                    mats.erase(mats.begin() + k);
                    mods[j].setMatieres(mats);
                    groupes[i].setModules(mods);
                    return true;
                }
            }
        }
    }
    return false;
}

bool GestionResultats::modifierMatiere(const std::string& idMatiere,const std::string& nomMatiere,double coef) {
    for (std::size_t i = 0; i < groupes.size(); ++i) {
        std::vector<GroupeModule> mods = groupes[i].getModules();
        bool trouve = false;
        for (std::size_t j = 0; j < mods.size(); ++j) {
            std::vector<Matiere> mats = mods[j].getMatieres();
            for (std::size_t k = 0; k < mats.size(); ++k) {
                if (mats[k].getIdMatiere() == idMatiere) {
                    mats[k].setNomMatiere(nomMatiere);
                    mats[k].setCoef(coef);
                    trouve = true;
                }
            }
            if (trouve)
                mods[j].setMatieres(mats);
        }
        if (trouve) {
            groupes[i].setModules(mods);
            return true;
        }
    }
    return false;
}

bool GestionResultats::supprimerNote(const std::string& idMatiere,int numInscription, TypeNote type) {
    for (std::size_t i = 0; i < notes.size(); ++i) {
        if (notes[i].getIdMatiere() == idMatiere &&
            notes[i].getNumInscription() == numInscription &&
            notes[i].getType() == type) {
            notes.erase(notes.begin() + i);
            return true;
        }
    }
    return false;
}
bool GestionResultats::modifierNote(const std::string& idMatiere,int numInscription, TypeNote type,double nouvelleValeur) {
    for (std::size_t i = 0; i < notes.size(); ++i) {
        if (notes[i].getIdMatiere() == idMatiere &&
            notes[i].getNumInscription() == numInscription &&
            notes[i].getType() == type) {
            notes[i].setValeur(nouvelleValeur);
            return true;
        }
    }
    return false;
}

bool GestionResultats::supprimerGroupeModule(const std::string& idGM) {
    for (std::size_t i = 0; i < groupes.size(); ++i) {
        std::vector<GroupeModule> mods = groupes[i].getModules();
        for (std::size_t j = 0; j < mods.size(); ++j) {
            if (mods[j].getIdGM() == idGM) {
                std::vector<Matiere> mats = mods[j].getMatieres();
                for (std::size_t k = 0; k < mats.size(); ++k)
                    supprimerNotesMatiere(notes, mats[k].getIdMatiere());
                mods.erase(mods.begin() + j);
                groupes[i].setModules(mods);
                return true;
            }
        }
    }
    return false;
}