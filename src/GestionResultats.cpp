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
    const std::vector<Note>& GestionResultats::getNotes() const
    {
        return notes;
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
