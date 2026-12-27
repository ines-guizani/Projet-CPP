# Projet-CPP
# Gestion des résultats des étudiants

Application console en C++ qui gère les données d'une classe et produit le procès-verbal (PV) des résultats d'un groupe d'étudiants.
Projet de Programmation Orientée Objet (C++), encadré par Mme Ichrak MEHREZ.

## Équipe
| Membre | Nom | Responsabilités |
|---|---|---|
| 1 | Islem Ben Salah | Classes `Personne`, `Etudiant`, `Enseignant` (Q1, Q2) |
| 2 | Mariem Laajimi | Classes `Matiere`, `GroupeModule`, `Groupe`, `Note` (Q1, Q2) |
| 3 | Mariem Jaffali | `GestionResultats` : moyennes, résultat et mention (Q4) |
| 4 | Ines Guizani (cheffe d'équipe) | Menu console, gestion des données (Q3), affichage du PV (Q4) |

## Fonctionnalités
- Ajouter, supprimer, modifier et afficher les enseignants, étudiants, matières, groupes de modules, groupes et notes
- Validation des valeurs par les classes (`std::invalid_argument`)
- Recherche d'un étudiant et affichage de ses notes
- Confirmation avant la suppression d'une matière qui a des notes
- Calcul des moyennes, du résultat et de la mention
- Affichage du PV d'un groupe
- Jeu de démonstration intégré

## Compilation et exécution
Depuis le dossier du projet, avec un compilateur C++17 :

```bash
g++ -std=c++17 -Wall -Wextra main.cpp src/*.cpp -o app.exe
.\app.exe
```

Sous Linux ou macOS : `./app.exe`.

## Test rapide
1/ Choisir `7` pour charger le jeu de démonstration.
2/ Choisir `8` puis saisir `G1`.

| Num_insc | Nom | Moyenne | Résultat | Mention |
|---|---|---|---|---|
| 101 | Ben Salah Ali | 12,00 | Admis | Assez Bien |
| 102 | Trabelsi Sara | 8,40 | Ajourne | |
| 103 | Gharbi Mehdi | 16,60 | Admis | Tres Bien |

## Structure
```
main.cpp      Point d'entrée
header/       Déclarations des classes et du menu (.h)
src/          Implémentations (.cpp)
  Menu.cpp             Menu console
  gestionDonnees.cpp   Ajout, suppression, modification
  afficherPV.cpp       Affichage du PV
  GestionResultats.cpp Calculs des moyennes, résultat et mention
  Personne.cpp, Etudiant.cpp, Enseignant.cpp
  Matiere.cpp, GroupeModule.cpp, Groupe.cpp, Note.cpp
```

## Conception
- `Etudiant` et `Enseignant` héritent de `Personne` (destructeur virtuel, `afficher` redéfinie).
- Les notes référencent la matière et l'étudiant par identifiant ; les matières référencent l'enseignant par identifiant.
- Les types de notes sont un `enum class`.

## Règles de calcul
- Notes entre 0 et 20 ; coefficients strictement positifs.
- Coefficients des notes : DS 0,3 ; TP 0,2 ; Examen 0,5.
- Moyenne d'une matière : moyenne pondérée des notes existantes.
- Moyenne d'un groupe de modules : pondérée par le coefficient des matières.
- Moyenne générale : pondérée par le coefficient des groupes de modules.
- Une matière sans note compte 0 et s'affiche `ABS`.
- Admis si la moyenne est supérieure ou égale à 10.

| Moyenne | Mention |
|---|---|
| [10 ; 12[ | Passable |
| [12 ; 14[ | Assez Bien |
| [14 ; 16[ | Bien |
| [16 ; 18[ | Très Bien |
| [18 ; 20] | Excellent |

## Limite connue
Les données ne sont pas sauvegardées dans des fichiers : elles sont perdues à la fermeture du programme.
