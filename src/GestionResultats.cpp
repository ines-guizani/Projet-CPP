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
