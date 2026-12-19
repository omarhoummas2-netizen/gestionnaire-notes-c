# Gestionnaire de notes universitaires (C)

Programme en C, en ligne de commande, pour gérer ses modules et calculer sa moyenne universitaire.

## Fonctionnalités

- Ajout de modules avec coefficients
- Saisie des notes (contrôle continu + examen)
- Calcul de la note de chaque module (40 % contrôle + 60 % examen) et de la moyenne générale pondérée
- Affichage de la mention (Passable, Assez bien, Bien, Très bien)
- Repérage des modules à rattraper (note inférieure à 10)
- Sauvegarde automatique dans `notes.csv` et rechargement au démarrage

## Compétences mises en pratique

- Tableaux et structures (`struct`)
- Fonctions et procédures
- Pointeurs et passage par référence
- Boucles et validation de saisie (`fgets`, `strtof`)
- Lecture et écriture de fichiers (`fopen`, `fprintf`, `sscanf`)

## Compilation et utilisation

```bash
gcc -o gestionnaire gestionnaire_notes.c
./gestionnaire
```

Sous Windows, lancez `gestionnaire.exe`.

Menu du programme :

1. Ajouter un module
2. Saisir / modifier les notes
3. Afficher le bilan
0. Quitter

## Format du fichier de sauvegarde

Le fichier `notes.csv` contient une ligne par module :

```
nom;coefficient;controle;examen;notes_saisies
```

## Améliorations prévues

- Suppression et modification d'un module
- Refus des modules en double
- Gestion de plusieurs semestres
