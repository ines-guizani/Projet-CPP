#include "../header/GestionResultats.h"
    double GestionResultats::moyenneMatiere(const std::string& idMatiere,int numInscription) const 
    {
       double sommeValeurs = 0.0;
       double sommeCoefs = 0.0;
       for ( const Note& note : notes)
       {
            if ( note.getIdMatiere() ==idMatiere && note.getNumInscription()==numInscription  )
                {
                double coef = coefTypeNote(note.getType());
                sommeCoefs += coef;
                sommeValeurs += note.getValeur() * coef; }
      
        }
       if ( sommeCoefs==0.0)
        {
            return 0.0;
        }  
       return  sommeValeurs / sommeCoefs;
    }
    GestionResultats::GestionResultats()
    {

    }
    void GestionResultats::ajouterNote(const Note& note)
    {
        notes.push_back(note);
    }
    const std::vector<Enseignant>& GestionResultats::getEnseignants() const
    {
        return enseignants;
    } 
    const std::vector<Groupe>& GestionResultats::getGroupes() const
    {
        return groupes;
    }
    const std::vector<Note>& GestionResultats::getNotes() const
    {
        return notes;
    }
    void GestionResultats::setEnseignants(const std::vector<Enseignant>& enseignants)
    {
        this->enseignants = enseignants;
    }
    void GestionResultats::setGroupes(const std::vector<Groupe>& groupes)
    {
        this->groupes = groupes;
    }
    void GestionResultats::setNotes(const std::vector<Note>& notes)
    {
        this->notes = notes;
    }
    GestionResultats::GestionResultats(const std::vector<Enseignant>& enseignants,
                                   const std::vector<Groupe>& groupes,
                                   const std::vector<Note>& notes)
    : enseignants(enseignants), groupes(groupes), notes(notes)
{
}

    double GestionResultats::moyenneGroupeModule(const GroupeModule& module, int numInscription) const
    {
        double sommeCoefs = 0.0;
        double sommeMoyCoefs = 0.0;
        const std::vector<Matiere> matieres = module.getMatieres();
        for(const Matiere&  matiere : matieres)
        {
            double moy =moyenneMatiere(matiere.getIdMatiere(),numInscription);
            
            double coef=matiere.getCoef();
            sommeCoefs += coef;
            sommeMoyCoefs+=moy*coef;

        }
        if (sommeCoefs == 0.0)
        {
            return 0.0;
        }
        return sommeMoyCoefs / sommeCoefs;
    }
    double GestionResultats::moyenneGenerale(const Groupe& groupe, int numInscription) const
    {
        double sommecoefGM = 0.0;
        double sommeMoyGMCoef = 0.0;
        const std::vector<GroupeModule> modules=groupe.getModules();
        for(const GroupeModule& module : modules)
        {
           double MoyGM = moyenneGroupeModule(module, numInscription);
           double coefGM = module.getCoefGM();
           sommecoefGM += coefGM;
           sommeMoyGMCoef += MoyGM * coefGM;
        }
        if (sommecoefGM == 0.0)
        {
            return 0.0;
        }
        return sommeMoyGMCoef / sommecoefGM;
    }
    std::string GestionResultats::resultat(double moyenne) const
    {
        if (moyenne >= 10.0)
        {
            return "Admis";
        }
        else
        {
            return "Ajourne";
        }
    }
    std::string GestionResultats::mention(double moyenne) const
    {
        if (moyenne >= 18.0)
        {
            return "Excellent";
        }
        else if (moyenne >= 16.0)
        {
            return "Tres Bien";
        }
        else if (moyenne >= 14.0)
        {
            return "Bien";
        }
        else if (moyenne >= 12.0)
        {
            return "Assez Bien";
        }
        else if (moyenne >= 10.0)
        {
            return "Passable";
        }
        else
        {
            return "";
        }
        
    }
    bool GestionResultats::aUneNote(const std::string& idMatiere, int numInscription) const
    {
        for (const Note& note : notes)
        {
        if (note.getIdMatiere() ==idMatiere && note.getNumInscription()==numInscription)
        {
            return true;
        }
    }
    return false;
    }
    std::ostream& operator<<(std::ostream& os,const GestionResultats& gestionResultats) {
    os << "GestionResultats{enseignants=" << gestionResultats.getEnseignants().size()
       << ", groupes=" << gestionResultats.getGroupes().size()
       << ", notes=" << gestionResultats.getNotes().size()
       << "}";
    return os;
}




