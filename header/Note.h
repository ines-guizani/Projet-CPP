#ifndef NOTE_H
#define NOTE_H

// Note.h

#include <string>
#include <iostream>

constexpr double COEF_NOTE_DS     = 0.3;
constexpr double COEF_NOTE_TP     = 0.2;
constexpr double COEF_NOTE_EXAMEN = 0.5;
enum class TypeNote { DS, TP, Examen };

std::string typeNoteEnTexte(TypeNote type);
double coefTypeNote(TypeNote type);


class Note {
private:
    std::string idMatiere;
    int numInscription;
    double valeur;
    TypeNote type;

public:
    Note();
    Note(const std::string& idMatiere, int numInscription,
         double valeur, TypeNote type);

    std::string getIdMatiere() const;
    int getNumInscription() const;
    double getValeur() const;
    TypeNote getType() const;
    
    void setIdMatiere(const std::string& idMatiere);
    void setNumInscription(int numInscription);
    void setValeur(double valeur);
    void setType(TypeNote type);

    friend std::ostream& operator<<(std::ostream& os, const Note& note);
};

#endif
