/*
 * Gestionnaire de notes / moyenne universitaire
 * Compilation : gcc -Wall -Wextra -o gestionnaire gestionnaire_notes.c
 * Exécution   : ./gestionnaire   (gestionnaire.exe sous Windows)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MODULES    20
#define TAILLE_NOM     50
#define FICHIER        "notes.csv"
#define POIDS_CONTROLE 0.4f   /* note du module = 40% contrôle + 60% examen */
#define POIDS_EXAMEN   0.6f
#define NOTE_VALIDATION 10.0f /* en dessous : module à rattraper */

typedef struct {
    char  nom[TAILLE_NOM];
    float coef;
    float controle;
    float examen;
    int   saisi;              /* 1 si les notes ont été saisies, 0 sinon */
} Module;

/* ---------- Saisie sécurisée ---------- */

/* Lit un réel entre min et max. Le résultat est renvoyé par pointeur
   (passage par référence) : on écrit dans *valeur. */
void lireReel(const char *invite, float min, float max, float *valeur)
{
    char buf[64], *fin;
    float v;

    while (1) {
        printf("%s", invite);
        if (fgets(buf, sizeof buf, stdin) == NULL) {
            printf("\nFin de saisie.\n");
            exit(0);
        }
        for (char *p = buf; *p; p++)      /* accepte la virgule : 12,5 */
            if (*p == ',') *p = '.';

        v = strtof(buf, &fin);
        if (fin == buf || (*fin != '\n' && *fin != '\0')) {
            printf("  Entree invalide, tapez un nombre.\n");
            continue;
        }
        if (v < min || v > max) {
            printf("  La valeur doit etre entre %.1f et %.1f.\n", min, max);
            continue;
        }
        *valeur = v;
        return;
    }
}

void lireEntier(const char *invite, int min, int max, int *valeur)
{
    float v;
    do {
        lireReel(invite, (float)min, (float)max, &v);
        if (v != (int)v)
            printf("  Tapez un nombre entier.\n");
    } while (v != (int)v);
    *valeur = (int)v;
}

void lireTexte(const char *invite, char *dest, int taille)
{
    while (1) {
        printf("%s", invite);
        if (fgets(dest, taille, stdin) == NULL) exit(0);
        dest[strcspn(dest, "\n")] = '\0';
        for (char *p = dest; *p; p++)     /* ';' est le separateur du CSV */
            if (*p == ';') *p = ' ';
        if (dest[0] != '\0') return;
        printf("  Le nom ne peut pas etre vide.\n");
    }
}

/* ---------- Calculs ---------- */

float noteModule(const Module *m)
{
    return POIDS_CONTROLE * m->controle + POIDS_EXAMEN * m->examen;
}

/* Moyenne ponderee des modules dont les notes sont saisies.
   Renvoie -1 s'il n'y en a aucun. */
float moyenneGenerale(const Module tab[], int nb)
{
    float somme = 0, sommeCoef = 0;
    for (int i = 0; i < nb; i++) {
        if (tab[i].saisi) {
            somme     += noteModule(&tab[i]) * tab[i].coef;
            sommeCoef += tab[i].coef;
        }
    }
    return (sommeCoef > 0) ? somme / sommeCoef : -1.0f;
}

const char *mention(float moy)
{
    if (moy >= 16) return "Tres bien";
    if (moy >= 14) return "Bien";
    if (moy >= 12) return "Assez bien";
    if (moy >= 10) return "Passable";
    return "Ajourne";
}

/* ---------- Fichier CSV ---------- */

void sauvegarder(const Module tab[], int nb)
{
    FILE *f = fopen(FICHIER, "w");
    if (f == NULL) {
        printf("  Erreur : impossible d'ecrire %s\n", FICHIER);
        return;
    }
    for (int i = 0; i < nb; i++)
        fprintf(f, "%s;%.2f;%.2f;%.2f;%d\n", tab[i].nom, tab[i].coef,
                tab[i].controle, tab[i].examen, tab[i].saisi);
    fclose(f);
}

void charger(Module tab[], int *nb)
{
    char ligne[200];
    FILE *f = fopen(FICHIER, "r");
    if (f == NULL) return;                /* premier lancement : rien a charger */

    *nb = 0;
    while (*nb < MAX_MODULES && fgets(ligne, sizeof ligne, f) != NULL) {
        Module m;
        if (sscanf(ligne, "%49[^;];%f;%f;%f;%d",
                   m.nom, &m.coef, &m.controle, &m.examen, &m.saisi) == 5) {
            tab[*nb] = m;
            (*nb)++;
        }
    }
    fclose(f);
    printf("%d module(s) charge(s) depuis %s\n", *nb, FICHIER);
}

/* ---------- Fonctionnalites du menu ---------- */

void ajouterModule(Module tab[], int *nb)
{
    if (*nb >= MAX_MODULES) {
        printf("  Nombre maximum de modules atteint (%d).\n", MAX_MODULES);
        return;
    }
    Module *m = &tab[*nb];
    lireTexte("Nom du module : ", m->nom, TAILLE_NOM);
    lireReel("Coefficient (0.5 a 10) : ", 0.5f, 10.0f, &m->coef);
    m->controle = m->examen = 0;
    m->saisi = 0;
    (*nb)++;
    sauvegarder(tab, *nb);
    printf("  Module ajoute.\n");
}

void saisirNotes(Module tab[], int nb)
{
    int choix;
    if (nb == 0) {
        printf("  Ajoutez d'abord un module.\n");
        return;
    }
    for (int i = 0; i < nb; i++)
        printf("  %d. %s (coef %.1f)%s\n", i + 1, tab[i].nom, tab[i].coef,
               tab[i].saisi ? "" : "  [notes a saisir]");

    lireEntier("Numero du module : ", 1, nb, &choix);
    Module *m = &tab[choix - 1];
    lireReel("Note de controle (0-20) : ", 0, 20, &m->controle);
    lireReel("Note d'examen (0-20)    : ", 0, 20, &m->examen);
    m->saisi = 1;
    sauvegarder(tab, nb);
    printf("  Notes enregistrees.\n");
}

void afficherBilan(const Module tab[], int nb)
{
    int nbRattrapage = 0;

    if (nb == 0) {
        printf("  Aucun module.\n");
        return;
    }
    printf("\n%-3s %-25s %5s %9s %9s %8s\n",
           "N", "Module", "Coef", "Controle", "Examen", "Note");
    printf("---------------------------------------------------------------\n");
    for (int i = 0; i < nb; i++) {
        if (tab[i].saisi)
            printf("%-3d %-25s %5.1f %9.2f %9.2f %8.2f %s\n", i + 1, tab[i].nom,
                   tab[i].coef, tab[i].controle, tab[i].examen,
                   noteModule(&tab[i]),
                   noteModule(&tab[i]) < NOTE_VALIDATION ? "<- a rattraper" : "");
        else
            printf("%-3d %-25s %5.1f %9s %9s %8s\n", i + 1, tab[i].nom,
                   tab[i].coef, "-", "-", "-");
    }

    float moy = moyenneGenerale(tab, nb);
    if (moy < 0) {
        printf("\nAucune note saisie pour l'instant.\n");
        return;
    }
    printf("\nMoyenne generale : %.2f/20  -> %s\n", moy, mention(moy));

    for (int i = 0; i < nb; i++)
        if (tab[i].saisi && noteModule(&tab[i]) < NOTE_VALIDATION) {
            if (nbRattrapage++ == 0) printf("Modules a rattraper :\n");
            printf("  - %s (%.2f)\n", tab[i].nom, noteModule(&tab[i]));
        }
    if (nbRattrapage == 0)
        printf("Aucun module a rattraper.\n");
}

int main(void)
{
    Module modules[MAX_MODULES];
    int nb = 0, choix;

    charger(modules, &nb);

    do {
        printf("\n===== GESTIONNAIRE DE NOTES =====\n");
        printf("1. Ajouter un module\n");
        printf("2. Saisir / modifier les notes\n");
        printf("3. Afficher le bilan\n");
        printf("0. Quitter\n");
        lireEntier("Votre choix : ", 0, 3, &choix);

        switch (choix) {
            case 1: ajouterModule(modules, &nb);  break;
            case 2: saisirNotes(modules, nb);     break;
            case 3: afficherBilan(modules, nb);   break;
        }
    } while (choix != 0);

    sauvegarder(modules, nb);
    printf("Donnees sauvegardees dans %s. A bientot !\n", FICHIER);
    return 0;
}
