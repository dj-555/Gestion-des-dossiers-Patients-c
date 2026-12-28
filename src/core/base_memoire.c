#include "base_memoire.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Alloue la mémoire initiale pour les 5 tableaux (capacité de départ = 4) */
void initialiserBase(BasePatients *base) {
    base->nombre = 0;
    base->capacite = 4;

    base->noms = (char **)malloc((size_t)base->capacite * sizeof(char *));
    base->ages = (int *)malloc((size_t)base->capacite * sizeof(int));
    base->adresses = (char **)malloc((size_t)base->capacite * sizeof(char *));
    base->maladies = (char **)malloc((size_t)base->capacite * sizeof(char *));
    base->dates = (Date *)malloc((size_t)base->capacite * sizeof(Date));

    if (!base->noms || !base->ages || !base->adresses || !base->maladies || !base->dates) {
        fprintf(stderr, "Erreur fatale : allocation mémoire impossible.\n");
        exit(EXIT_FAILURE);
    }
}

/* Double la taille des 5 tableaux quand ils sont pleins */
void assurerCapacite(BasePatients *base) {
    if (base->nombre < base->capacite) {
        return;
    }

    int nouvelleCapacite = base->capacite * 2;
    char **noms = (char **)realloc(base->noms, (size_t)nouvelleCapacite * sizeof(char *));
    int *ages = (int *)realloc(base->ages, (size_t)nouvelleCapacite * sizeof(int));
    char **adresses = (char **)realloc(base->adresses, (size_t)nouvelleCapacite * sizeof(char *));
    char **maladies = (char **)realloc(base->maladies, (size_t)nouvelleCapacite * sizeof(char *));
    Date *dates = (Date *)realloc(base->dates, (size_t)nouvelleCapacite * sizeof(Date));

    if (!noms || !ages || !adresses || !maladies || !dates) {
        fprintf(stderr, "Erreur fatale : réallocation mémoire impossible.\n");
        exit(EXIT_FAILURE);
    }

    base->noms = noms;
    base->ages = ages;
    base->adresses = adresses;
    base->maladies = maladies;
    base->dates = dates;
    base->capacite = nouvelleCapacite;
}

/* Ajoute un dossier patient complet dans les 5 tableaux */
void ajouterDossierDansBase(BasePatients *base, const char *nom, int age,
                            const char *adresse, const char *maladie, Date date) {
    assurerCapacite(base);
    int i = base->nombre;

    /* Allocation exacte pour chaque chaîne de caractères */
    base->noms[i] = (char *)malloc(strlen(nom) + 1);
    base->adresses[i] = (char *)malloc(strlen(adresse) + 1);
    base->maladies[i] = (char *)malloc(strlen(maladie) + 1);

    if (!base->noms[i] || !base->adresses[i] || !base->maladies[i]) {
        fprintf(stderr, "Erreur fatale : allocation mémoire pour un dossier.\n");
        exit(EXIT_FAILURE);
    }

    strcpy(base->noms[i], nom);
    base->ages[i] = age;
    strcpy(base->adresses[i], adresse);
    strcpy(base->maladies[i], maladie);
    base->dates[i] = date;
    base->nombre++;
}

/* Libère uniquement les chaînes de chaque dossier (garde les tableaux prêts) */
void viderDossiers(BasePatients *base) {
    for (int i = 0; i < base->nombre; i++) {
        free(base->noms[i]);
        free(base->adresses[i]);
        free(base->maladies[i]);
    }
    base->nombre = 0;
}

/* Libère toute la mémoire de la base avant de quitter le programme */
void libererBase(BasePatients *base) {
    viderDossiers(base);
    free(base->noms);
    free(base->ages);
    free(base->adresses);
    free(base->maladies);
    free(base->dates);

    base->noms = NULL;
    base->ages = NULL;
    base->adresses = NULL;
    base->maladies = NULL;
    base->dates = NULL;
    base->capacite = 0;
}
