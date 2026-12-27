#include "../header/Menu.h"
#include "../header/GestionResultats.h"
#include <iostream>
#include <limits>
#include <cstdlib>
#include <string>
#include <vector>

static void entete(const std::string& titre) {
    std::cout << "\n-" << titre << "-\n";
}

static int lireEntier(const std::string& invite) {
    int valeur;
    while (true) {
        std::cout << invite;
        if (std::cin >> valeur) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return valeur;
        }
        if (std::cin.eof()) {
            std::cout << "\nFin des entrees.Au revoir\n";
            std::exit(0);
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Saisie invalide : entrez un nombre entier!\n";
    }
}

static std::string lireTexte(const std::string& invite) {
    std::cout << invite;
    std::string texte;
    if (!std::getline(std::cin, texte)) {
        std::cout << "\nFin des entrees. Au revoir.\n";
        std::exit(0);
    }
    return texte;
}

static void afficherGroupesExistants(GestionResultats& g) {
    const std::vector<Groupe>& liste = g.getGroupes();
    if (liste.empty()) {
        std::cout << "(aucun groupe : creez d'abord un groupe)\n";
        return;
    }
    for (std::size_t i = 0; i < liste.size(); ++i)
        std::cout << " " << liste[i] << "\n";
}

static void afficherPVMenu(GestionResultats& g) {
    entete("AFFICHER LE PV D'UN GROUPE");
    afficherGroupesExistants(g);
    std::string idGroupe = lireTexte("Id du groupe : ");
    const std::vector<Groupe>& liste = g.getGroupes();
    for (std::size_t i = 0; i < liste.size(); ++i) {
        if (liste[i].getIdGroupe() == idGroupe) {
            g.afficherPV(liste[i]);
            return;
        }
    }
    std::cout << "Groupe introuvable!\n";
}

static void ajouterEnseignantMenu(GestionResultats& g) {
    entete("AJOUTER UN ENSEIGNANT");
    int id = lireEntier("Id : ");
    if (g.enseignantExiste(id)) {
        std::cout << "Erreur : un enseignant avec l'id " 
                  << id
                  << " existe deja!\n";
        return;
    }
    std::string nom = lireTexte("Nom : ");
    std::string prenom = lireTexte("Prenom : ");
    std::string mail = lireTexte("Mail (doit contenir un @) : ");
    std::string cnss = lireTexte("CNSS (chiffres uniquement) : ");
    try {
        Enseignant e(id, nom, prenom, mail, cnss);
        g.ajouterEnseignant(e);
        std::cout << "Enseignant ajoute : " << e << "!\n";
    } catch (const std::invalid_argument& ex) {
        std::cout << "Valeur invalide : " << ex.what() << "!\n";
    }
}

static void supprimerEnseignantMenu(GestionResultats& g) {
    entete("SUPPRIMER UN ENSEIGNANT");
    int id = lireEntier("Id de l'enseignant a supprimer : ");
    if (!g.enseignantExiste(id)) {
        std::cout << "Aucun enseignant avec l'id " << id << "!\n";
        return;
    }
    if (g.supprimerEnseignant(id))
        std::cout << "Enseignant supprime!\n";
    else std::cout << "Impossible : il enseigne une matiere!!\n";
}

static void modifierEnseignantMenu(GestionResultats& g) {
    entete("MODIFIER UN ENSEIGNANT");
    int id = lireEntier("Id de l'enseignant a modifier : ");
    if (!g.enseignantExiste(id)) {
        std::cout << "Aucun enseignant avec l'id " << id << "!\n";
        return;
    }
    std::string nom = lireTexte("Nouveau nom : ");
    std::string prenom = lireTexte("Nouveau prenom : ");
    std::string mail = lireTexte("Nouveau mail : ");
    try {
        g.modifierEnseignant(id, nom, prenom, mail);
        std::cout << "Enseignant modifie!\n";
    } catch (const std::invalid_argument& ex) {
        std::cout << "Valeur invalide : " << ex.what() << "!\n";
    }
}

static void afficherEnseignantsMenu(GestionResultats& g) {
    entete("LISTE DES ENSEIGNANTS");
    const std::vector<Enseignant>& liste = g.getEnseignants();
    if (liste.empty()) {
        std::cout << "Aucun enseignant enregistre!\n";
        return;
    }
    for (std::size_t i = 0; i < liste.size(); ++i)
        std::cout << " " << liste[i] << "\n";
}

static void gererEnseignants(GestionResultats& g) {
    while (true) {
        entete("GERER LES ENSEIGNANTS");
        std::cout <<"1/ Ajouter\n"
                  <<"2/ Supprimer\n"
                  <<"3/ Modifier\n"
                  <<"4/ Afficher la liste\n"
                  <<"0/ Retour\n";
        int choix = lireEntier("Votre choix : ");
        if (choix == 0) return;
        switch (choix) {
            case 1: ajouterEnseignantMenu(g); break;
            case 2: supprimerEnseignantMenu(g); break;
            case 3: modifierEnseignantMenu(g); break;
            case 4: afficherEnseignantsMenu(g); break;
            default: std::cout << "Choix invalide!\n";
        }
    }
}

static bool confirmer(const std::string& invite) {
    std::string reponse = lireTexte(invite);
    return (!reponse.empty() && (reponse[0] == 'o' || reponse[0] == 'O'));
}

static void ajouterGroupeMenu(GestionResultats& g) {
    entete("AJOUTER UN GROUPE");
    std::string idGroupe = lireTexte("Id du groupe : ");
    if (g.groupeExiste(idGroupe)) {
        std::cout << "Erreur : cet id de groupe existe deja!\n";
        return;
    }
    std::string niveau = lireTexte("Niveau (Premiere, Deuxieme,...): ");
    std::string diplome = lireTexte("Diplome (ING, Master, LMD,...): ");
    std::string specialite = lireTexte("Specialite (INF, INDUS,...): ");
    int num = lireEntier("Numero du groupe (>= 1) : ");
    try {
        Groupe gr(idGroupe, niveau, diplome, specialite, num);
        g.ajouterGroupe(gr);
        std::cout << "Groupe ajoute!\n";
    } catch (const std::invalid_argument& ex) {
        std::cout << "Valeur invalide : " << ex.what() << "!\n";
    }
}

static void supprimerGroupeMenu(GestionResultats& g) {
    entete("SUPPRIMER UN GROUPE");
    std::string idGroupe = lireTexte("Id du groupe a supprimer : ");
    if (!g.groupeExiste(idGroupe)) {
        std::cout << "Groupe introuvable!\n";
        return;
    }
    if (confirmer("Supprimer le groupe et les notes de ses etudiants ? (o/n): ")) {
        if (g.supprimerGroupe(idGroupe))
            std::cout << "Groupe supprime!\n";
    } else {
        std::cout << "Suppression annulee!\n";
    }
}

static void modifierGroupeMenu(GestionResultats& g) {
    entete("MODIFIER UN GROUPE");
    std::string idGroupe = lireTexte("Id du groupe a modifier : ");
    if (!g.groupeExiste(idGroupe)) {
        std::cout << "Groupe introuvable!\n";
        return;
    }
    std::string niveau = lireTexte("Nouveau niveau : ");
    std::string diplome = lireTexte("Nouveau diplome : ");
    std::string specialite = lireTexte("Nouvelle specialite : ");
    int num = lireEntier("Nouveau numero (>= 1) : ");
    try {
        g.modifierGroupe(idGroupe, niveau, diplome, specialite, num);
        std::cout << "Groupe modifie!\n";
    } catch (const std::invalid_argument& ex) {
        std::cout << "Valeur invalide : " << ex.what() << "!\n";
    }
}

static void afficherGroupeDetail(const Groupe& gr) {
    std::cout << " " << gr << "\n";
    std::vector<GroupeModule> mods = gr.getModules();
    for (std::size_t j = 0; j < mods.size(); ++j) {
        std::cout << "   " << mods[j] << "\n";
        std::vector<Matiere> mats = mods[j].getMatieres();
        for (std::size_t k = 0; k < mats.size(); ++k)
            std::cout << "     " << mats[k] << "\n";
    }
    std::vector<Etudiant> etuds = gr.getEtudiants();
    for (std::size_t j = 0; j < etuds.size(); ++j)
        std::cout << "   " << etuds[j] << "\n";
}

static void gererGroupes(GestionResultats& g) {
    while (true) {
        entete("GERER LES GROUPES");
        std::cout <<"1/ Ajouter\n"
                  <<"2/ Supprimer\n"
                  <<"3/ Modifier\n"
                  <<"4/ Afficher et rechercher\n"
                  <<"0/ Retour\n";
        int choix = lireEntier("Votre choix : ");
        if (choix == 0) return;
        if (choix == 1) {
            ajouterGroupeMenu(g);
        } else if (choix == 2) {
            supprimerGroupeMenu(g);
        } else if (choix == 3) {
            modifierGroupeMenu(g);
        } else if (choix == 4) {
        std::string idGroupe = lireTexte("Id du groupe (vide = tous) : ");
            const std::vector<Groupe>& liste = g.getGroupes();
            if (idGroupe.empty()) {
                for (std::size_t i = 0; i < liste.size(); ++i)
                    afficherGroupeDetail(liste[i]);
            } else {
                bool trouve = false;
                for (std::size_t i = 0; i < liste.size(); ++i)
                    if (liste[i].getIdGroupe() == idGroupe) {
                        afficherGroupeDetail(liste[i]);
                        trouve = true;
                    }
                if (!trouve)
                    std::cout << "Groupe introuvable!\n";
            }
        } else {
            std::cout << "Choix invalide!\n";
        }
    }
}

static void ajouterEtudiantMenu(GestionResultats& g) {
    entete("AJOUTER UN ETUDIANT");
    afficherGroupesExistants(g);
    std::string idGroupe = lireTexte("Id du groupe de l'etudiant : ");
    if (!g.groupeExiste(idGroupe)) {
        std::cout << "Groupe introuvable.\n";
        return;
    }
    int id = lireEntier("Id : ");
    int num = lireEntier("Num_inscription : ");
    if (g.numInscriptionExiste(num)) {
        std::cout << "Erreur : le num_inscription " << num
                  << " existe deja!\n";
        return;
    }
    std::string nom = lireTexte("Nom : ");
    std::string prenom = lireTexte("Prenom : ");
    std::string mail = lireTexte("Mail (avec @) : ");
    try {
        Etudiant e(id, nom, prenom, mail, num);
        if (g.ajouterEtudiant(idGroupe, e))
            std::cout << "Etudiant ajoute : " << e << "!\n";
        else
            std::cout << "Ajout impossible!\n";
    } catch (const std::invalid_argument& ex) {
        std::cout << "Valeur invalide : " << ex.what() << "!\n";
    }
}

static void supprimerEtudiantMenu(GestionResultats& g) {
    entete("SUPPRIMER UN ETUDIANT");
    int num = lireEntier("Num_inscription a supprimer : ");
    if (!g.numInscriptionExiste(num)) {
        std::cout << "Aucun etudiant avec ce num_inscription!\n";
        return;
    }
    if (confirmer("Supprimer aussi toutes ses notes ? (o/n) : ")) {
        if (g.supprimerEtudiant(num))
            std::cout << "Etudiant supprime!\n";
    } else {
        std::cout << "Suppression annulee!\n";
    }
}

static void modifierEtudiantMenu(GestionResultats& g) {
    entete("MODIFIER UN ETUDIANT");
    int num = lireEntier("Num_inscription a modifier : ");
    if (!g.numInscriptionExiste(num)) {
        std::cout << "Aucun etudiant avec ce num_inscription!\n";
        return;
    }
    std::string nom = lireTexte("Nouveau nom : ");
    std::string prenom = lireTexte("Nouveau prenom : ");
    std::string mail = lireTexte("Nouveau mail : ");
    try {
        g.modifierEtudiant(num, nom, prenom, mail);
        std::cout << "Etudiant modifie!\n";
    } catch (const std::invalid_argument& ex) {
        std::cout << "Valeur invalide : " << ex.what() << "!\n";
    }
}

static void rechercherEtudiantMenu(GestionResultats& g) {
    entete("RECHERCHER UN ETUDIANT");
    int num = lireEntier("Num_inscription recherche : ");
    bool trouve = false;
    const std::vector<Groupe>& groupes = g.getGroupes();
    for (std::size_t i = 0; i < groupes.size() && !trouve; ++i) {
        std::vector<Etudiant> etuds = groupes[i].getEtudiants();
        for (std::size_t j = 0; j < etuds.size(); ++j) {
            if (etuds[j].getNumInscription() == num) {
                std::cout << " " << etuds[j] << "\n"
                          << " Groupe : " << groupes[i].getIdGroupe() << "\n";
                trouve = true;
                break;
            }
        }
    }
    if (!trouve) {
        std::cout << "Aucun etudiant avec ce num_inscription!\n";
        return;
    }
    std::cout << " Notes :\n";
    const std::vector<Note>& notes = g.getNotes();
    bool uneNote = false;
    for (std::size_t i = 0; i < notes.size(); ++i) {
        if (notes[i].getNumInscription() == num) {
            std::cout << "  " << notes[i] << "\n";
            uneNote = true;
        }
    }
    if (!uneNote)
        std::cout << "  (aucune note)\n";
}

static void gererEtudiants(GestionResultats& g) {
    while (true) {
        entete("GERER LES ETUDIANTS");
        std::cout <<"1/ Ajouter\n"
                  <<"2/ Supprimer\n"
                  <<"3/ Modifier\n"
                  <<"4/ Afficher et rechercher\n"
                  <<"0/ Retour\n";
        int choix = lireEntier("Votre choix : ");
        if (choix == 0) return;
        switch (choix) {
            case 1: ajouterEtudiantMenu(g); break;
            case 2: supprimerEtudiantMenu(g); break;
            case 3: modifierEtudiantMenu(g); break;
            case 4: rechercherEtudiantMenu(g); break;
            default: std::cout << "Choix invalide!\n";
        }
    }
}

static double lireDouble(const std::string& invite) {
    double valeur;
    while (true) {
        std::cout << invite;
        if (std::cin >> valeur) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return valeur;
        }
        if (std::cin.eof()) {
            std::cout << "\nFin des entrees. Au revoir\n";
            std::exit(0);
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Saisie invalide : entrez un nombre!\n";
    }
}

static void afficherGMExistants(GestionResultats& g) {
    const std::vector<Groupe>& groupes = g.getGroupes();
    bool vide = true;
    for (std::size_t i = 0; i < groupes.size(); ++i) {
        std::vector<GroupeModule> mods = groupes[i].getModules();
        for (std::size_t j = 0; j < mods.size(); ++j) {
            std::cout << " " << mods[j]
                      << "  [dans le groupe " << groupes[i].getIdGroupe() << "]\n";
            vide = false;
        }
    }
    if (vide)
        std::cout << "aucun groupe de modules!\n";
}

static void ajouterGroupeModuleMenu(GestionResultats& g) {
    entete("AJOUTER UN GROUPE DE MODULES");
    afficherGroupesExistants(g);
    std::string idGroupe = lireTexte("Id du groupe cible : ");
    if (!g.groupeExiste(idGroupe)) {
        std::cout << "Groupe introuvable!\n";
        return;
    }
    std::string idGM = lireTexte("Id du groupe de modules : ");
    if (g.gmExiste(idGM)) {
        std::cout << "Erreur : cet idGM existe deja!\n";
        return;
    }
    std::string nomGM = lireTexte("Nom (ex : Informatique) : ");
    double coefGM = lireDouble("Coefficient du GM (> 0) : ");
    std::cout << "Premiere matiere du GM :\n";
    std::string idMatiere = lireTexte("  Id de la matiere : ");
    std::string nomMatiere = lireTexte("  Nom de la matiere : ");
    double coef = lireDouble("  Coefficient (> 0) : ");
    int idEns = lireEntier("  Id de l'enseignant : ");
    if (!g.enseignantExiste(idEns)) {
        std::cout << "Erreur : enseignant inexistant (creez-le d'abord)!\n";
        return;
    }
    try {
        Matiere m(idMatiere, nomMatiere, coef, idEns);
        std::vector<Matiere> mats;
        mats.push_back(m);
        GroupeModule gm(idGM, nomGM, coefGM, mats);
        while (confirmer("Ajouter une autre matiere a ce GM ? (o/n) : ")) {
            std::string idM = lireTexte("  Id de la matiere : ");
            bool dejaPris = g.matiereExiste(idM);
            std::vector<Matiere> nouvelles = gm.getMatieres();
            for (std::size_t i = 0; i < nouvelles.size(); ++i)
                if (nouvelles[i].getIdMatiere() == idM)
                    dejaPris = true;
            if (dejaPris) {
                std::cout << "  Erreur : idMatiere deja pris!\n";
                continue;
            }
            std::string nomM = lireTexte("  Nom de la matiere : ");
            double c = lireDouble("  Coefficient (> 0) : ");
            int idE = lireEntier("  Id de l'enseignant : ");
            if (!g.enseignantExiste(idE)) {
                std::cout << "  Erreur : enseignant inexistant!\n";
                continue;
            }
            gm.ajouterMatiere(Matiere(idM, nomM, c, idE));
        }
        if (g.ajouterGroupeModule(idGroupe, gm))
            std::cout << "Groupe de modules ajoute!\n";
        else
            std::cout << "Ajout impossible (id deja pris ?)!\n";
    } catch (const std::invalid_argument& ex) {
        std::cout << "Valeur invalide : " << ex.what() << "!\n";
    }
}

static void modifierGroupeModuleMenu(GestionResultats& g) {
    entete("MODIFIER UN GROUPE DE MODULES");
    std::string idGM = lireTexte("IdGM a modifier : ");
    if (!g.gmExiste(idGM)) {
        std::cout << "Groupe de modules introuvable!\n";
        return;
    }
    std::string nomGM = lireTexte("Nouveau nom : ");
    double coefGM = lireDouble("Nouveau coefficient (> 0) : ");
    try {
        g.modifierGroupeModule(idGM, nomGM, coefGM);
        std::cout << "Groupe de modules modifie!\n";
    } catch (const std::invalid_argument& ex) {
        std::cout << "Valeur invalide : " << ex.what() << "!\n";
    }
}

static void supprimerGroupeModuleMenu(GestionResultats& g) {
    entete("SUPPRIMER UN GROUPE DE MODULES");
    std::string idGM = lireTexte("IdGM a supprimer : ");
    if (!g.gmExiste(idGM)) {
        std::cout << "Groupe de modules introuvable!!\n";
        return;
    }
    if (confirmer("Supprimer aussi ses matieres et leurs notes ? (o/n) : ")) {
        if (g.supprimerGroupeModule(idGM))
            std::cout << "Groupe de modules supprime!\n";
    } else {
        std::cout << "Suppression annulee!\n";
    }
}

static void gererGroupesModules(GestionResultats& g) {
    while (true) {
        entete("GERER LES GROUPES DE MODULES");
        std::cout <<"1/ Ajouter\n"
                  <<"2/ Modifier\n"
                  <<"3/ Afficher la liste\n"
                  <<"4/ Supprimer\n"
                  <<"0/ Retour\n";
        int choix = lireEntier("Votre choix : ");
        if (choix == 0) return;
        if (choix == 1) {
            ajouterGroupeModuleMenu(g);
        } else if (choix == 2) {
            modifierGroupeModuleMenu(g);
        } else if (choix == 3) {
            afficherGMExistants(g);
        } else if (choix == 4) {
            supprimerGroupeModuleMenu(g);
        } else {
            std::cout << "Choix invalide.\n";
        }
    }
}

static void afficherMatieresExistantes(GestionResultats& g) {
    const std::vector<Groupe>& groupes = g.getGroupes();
    bool vide = true;
    for (std::size_t i = 0; i < groupes.size(); ++i) {
        std::vector<GroupeModule> mods = groupes[i].getModules();
        for (std::size_t j = 0; j < mods.size(); ++j) {
            std::vector<Matiere> mats = mods[j].getMatieres();
            for (std::size_t k = 0; k < mats.size(); ++k) {
                std::cout << " " << mats[k] << "  [GM " << mods[j].getIdGM()
                          << ", groupe " << groupes[i].getIdGroupe() << "]\n";
                vide = false;
            }
        }
    }
    if (vide)
        std::cout << "aucune matiere!\n";
}

static void ajouterMatiereMenu(GestionResultats& g) {
    entete("AJOUTER UNE MATIERE");
    afficherMatieresExistantes(g);
    std::string idGroupe = lireTexte("Id du groupe : ");
    std::string idGM = lireTexte("Id du groupe de modules : ");
    std::string idMatiere = lireTexte("Id de la matiere : ");
    if (g.matiereExiste(idMatiere)) {
        std::cout << "Erreur : idMatiere deja pris!\n";
        return;
    }
    std::string nomMatiere = lireTexte("Nom de la matiere : ");
    double coef = lireDouble("Coefficient (> 0) : ");
    int idEns = lireEntier("Id de l'enseignant : ");
    if (!g.enseignantExiste(idEns)) {
        std::cout << "Erreur : enseignant inexistant (creez-le d'abord)!\n";
        return;
    }
    try {
        Matiere m(idMatiere, nomMatiere, coef, idEns);
        if (g.ajouterMatiere(idGroupe, idGM, m))
            std::cout << "Matiere ajoutee.\n";
        else
            std::cout << "Ajout impossible (groupe ou GM introuvable)!\n";
    } catch (const std::invalid_argument& ex) {
        std::cout << "Valeur invalide : " << ex.what() << "\n";
    }
}

static void supprimerMatiereMenu(GestionResultats& g) {
    entete("SUPPRIMER UNE MATIERE");
    afficherMatieresExistantes(g);
    std::string idMatiere = lireTexte("Id de la matiere a supprimer : ");
    if (!g.matiereExiste(idMatiere)) {
        std::cout << "Matiere introuvable!\n";
        return;
    }
    if (g.matiereADesNotes(idMatiere)) {
        std::cout << "ATTENTION : cette matiere possede des notes!!\n";
        if (!confirmer("Supprimer quand meme (les notes seront perdues) ? (o/n) : ")) {
            std::cout << "Suppression annulee!\n";
            return;
        }
    }
    if (g.supprimerMatiere(idMatiere))
        std::cout << "Matiere supprimee!\n";
    else std::cout << "Impossible : derniere matiere du module!\n";
}

static void modifierMatiereMenu(GestionResultats& g) {
    entete("MODIFIER UNE MATIERE");
    afficherMatieresExistantes(g);
    std::string idMatiere = lireTexte("Id de la matiere a modifier : ");
    if (!g.matiereExiste(idMatiere)) {
        std::cout << "Matiere introuvable!\n";
        return;
    }
    std::string nomMatiere = lireTexte("Nouveau nom : ");
    double coef = lireDouble("Nouveau coefficient (> 0) : ");
    try {
        g.modifierMatiere(idMatiere, nomMatiere, coef);
        std::cout << "Matiere modifiee!\n";
    } catch (const std::invalid_argument& ex) {
        std::cout << "Valeur invalide : " << ex.what() << "!\n";
    }
}

static void gererMatieres(GestionResultats& g) {
    while (true) {
        entete("GERER LES MATIERES");
        std::cout <<"1/ Ajouter\n"
                  <<"2/ Supprimer\n"
                  <<"3/ Modifier\n"
                  <<"4/ Afficher la liste\n"
                  <<"0/ Retour\n";
        int choix = lireEntier("Votre choix : ");
        if (choix == 0) return;
        switch (choix) {
            case 1: ajouterMatiereMenu(g); break;
            case 2: supprimerMatiereMenu(g); break;
            case 3: modifierMatiereMenu(g); break;
            case 4: afficherMatieresExistantes(g); break;
            default: std::cout << "Choix invalide!\n";
        }
    }
}

static TypeNote lireTypeNote() {
    while (true) {
        int t = lireEntier("Type de note (1=DS, 2=TP, 3=Examen) : ");
        if (t == 1) return TypeNote::DS;
        if (t == 2) return TypeNote::TP;
        if (t == 3) return TypeNote::Examen;
        std::cout << "Choix invalide (1, 2 ou 3)!\n";
    }
}

static void ajouterNoteMenu(GestionResultats& g) {
    entete("AJOUTER UNE NOTE");
    afficherMatieresExistantes(g);
    std::string idMatiere = lireTexte("Id de la matiere : ");
    if (!g.matiereExiste(idMatiere)) {
        std::cout << "Matiere introuvable!\n";
        return;
    }
    int num = lireEntier("Num_inscription de l'etudiant : ");
    if (!g.numInscriptionExiste(num)) {
        std::cout << "Etudiant introuvable!\n";
        return;
    }
    TypeNote type = lireTypeNote();
    double valeur = lireDouble("Valeur (entre 0 et 20) : ");
    try {
        Note n(idMatiere, num, valeur, type);
        if (g.ajouterNote(n))
            std::cout << "Note ajoutee : " << n << "\n";
        else
            std::cout << "Ajout impossible (matiere ou etudiant inexistant ou note de ce type deja existante : modifiez-la)!\n";
    } catch (const std::invalid_argument& ex) {
        std::cout << "Valeur invalide : " << ex.what() << "!\n";
    }
}

static void supprimerNoteMenu(GestionResultats& g) {
    entete("SUPPRIMER UNE NOTE");
    std::string idMatiere = lireTexte("Id de la matiere : ");
    int num = lireEntier("Num_inscription : ");
    TypeNote type = lireTypeNote();
    if (g.supprimerNote(idMatiere, num, type))
        std::cout << "Note supprimee!\n";
    else
        std::cout << "Note introuvable!\n";
}

static void modifierNoteMenu(GestionResultats& g) {
    entete("MODIFIER UNE NOTE");
    std::string idMatiere = lireTexte("Id de la matiere : ");
    int num = lireEntier("Num_inscription : ");
    TypeNote type = lireTypeNote();
    double valeur = lireDouble("Nouvelle valeur (0 a 20) : ");
    try {
        if (g.modifierNote(idMatiere, num, type, valeur))
            std::cout << "Note modifiee!\n";
        else
            std::cout << "Note introuvable!\n";
    } catch (const std::invalid_argument& ex) {
        std::cout << "Valeur invalide : " << ex.what() << "!\n";
    }
}

static void afficherNotesMenu(GestionResultats& g) {
    entete("LISTE DES NOTES");
    const std::vector<Note>& liste = g.getNotes();
    if (liste.empty()) {
        std::cout << "Aucune note enregistree!\n";
        return;
    }
    for (std::size_t i = 0; i < liste.size(); ++i)
        std::cout << " " << liste[i] << "\n";
}

static void gererNotes(GestionResultats& g) {
    while (true) {
        entete("GERER LES NOTES");
        std::cout <<"1/ Ajouter\n"
                  <<"2/ Supprimer\n"
                  <<"3/ Modifier\n"
                  <<"4/ Afficher toutes les notes\n"
                  <<"0/ Retour\n";
        int choix = lireEntier("Votre choix : ");
        if (choix == 0) return;
        switch (choix) {
            case 1: ajouterNoteMenu(g); break;
            case 2: supprimerNoteMenu(g); break;
            case 3: modifierNoteMenu(g); break;
            case 4: afficherNotesMenu(g); break;
            default: std::cout << "Choix invalide!\n";
        }
    }
}

void chargerJeuDemonstration(GestionResultats& gestion) {
    entete("CHARGEMENT DU JEU DE DEMONSTRATION");
    Enseignant ens1(10, "Mehrez", "Ichrak", "ichrak.mehrez@fst.utm.tn", "12345678");
    gestion.ajouterEnseignant(ens1);
    std::vector<Matiere> matsInfo;
    matsInfo.push_back(Matiere("POO", "POO", 2.0, 10));
    matsInfo.push_back(Matiere("BD", "BD", 1.0, 10));
    GroupeModule gmInfo("GM-INFO", "Info", 3.0, matsInfo);
    std::vector<Matiere> matsMath;
    matsMath.push_back(Matiere("AN", "Analyse", 1.0, 10));
    matsMath.push_back(Matiere("AG", "Algebre", 1.0, 10));
    GroupeModule gmMath("GM-MATH", "Maths", 2.0, matsMath);
    Groupe groupe("G1", "Premiere", "ING", "INF", 1);
    groupe.ajouterModule(gmInfo);
    groupe.ajouterModule(gmMath);
    groupe.ajouterEtudiant(Etudiant(1, "Ben Salah", "Ali", "ali.bensalah@fst.tn", 101));
    groupe.ajouterEtudiant(Etudiant(2, "Trabelsi", "Sara", "sara.trabelsi@fst.tn", 102));
    groupe.ajouterEtudiant(Etudiant(3, "Gharbi", "Mehdi", "mehdi.gharbi@fst.tn", 103));
    gestion.ajouterGroupe(groupe);
    gestion.ajouterNote(Note("POO", 101, 14.0, TypeNote::Examen));
    gestion.ajouterNote(Note("BD", 101, 11.0, TypeNote::Examen));
    gestion.ajouterNote(Note("AN", 101, 12.0, TypeNote::Examen));
    gestion.ajouterNote(Note("AG", 101, 9.0, TypeNote::Examen));
    gestion.ajouterNote(Note("POO", 102, 8.0, TypeNote::Examen));
    gestion.ajouterNote(Note("BD", 102, 10.0, TypeNote::Examen));
    gestion.ajouterNote(Note("AN", 102, 9.0, TypeNote::Examen));
    gestion.ajouterNote(Note("AG", 102, 7.0, TypeNote::Examen));
    gestion.ajouterNote(Note("POO", 103, 17.0, TypeNote::Examen));
    gestion.ajouterNote(Note("BD", 103, 16.0, TypeNote::Examen));
    gestion.ajouterNote(Note("AN", 103, 15.0, TypeNote::Examen));
    gestion.ajouterNote(Note("AG", 103, 18.0, TypeNote::Examen));
    std::cout << "Jeu de demonstration charge..\n"
              <<"Affichez maintenant le PV pour verifier\n";
}

void menuPrincipal() {
    GestionResultats gestion;
    while (true) {
        std::cout << "\nGESTION DES RESULTATS DES ETUDIANTS\n"
                  <<"1/ Gerer les enseignants\n"
                  <<"2/ Gerer les etudiants\n"
                  <<"3/ Gerer les matieres\n"
                  <<"4/ Gerer les groupes de modules\n"
                  <<"5/ Gerer les groupes\n"
                  <<"6/ Gerer les notes\n"
                  <<"7/ Charger le jeu de demonstration\n"
                  <<"8/ Afficher le PV d'un groupe\n"
                  <<"0/ Quitter\n";
        int choix = lireEntier("Votre choix : ");
        switch (choix) {
            case 1:
                gererEnseignants(gestion);
                break;
            case 2:
                gererEtudiants(gestion);
                break;
            case 3:
                gererMatieres(gestion);
                break;
            case 4:
                gererGroupesModules(gestion);
                break;
            case 5:
                gererGroupes(gestion);
                break;
            case 6:
                gererNotes(gestion);
                break;
            case 7:
                chargerJeuDemonstration(gestion);
                break;
            case 8:
                afficherPVMenu(gestion);
                break;
            case 0:
                std::cout << "Au revoir\n";
                return;
            default:
                std::cout << "Choix invalide!\n";
        }
    }
}