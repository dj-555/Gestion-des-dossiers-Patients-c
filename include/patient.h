#ifndef PATIENT_H
#define PATIENT_H

/* ========================================================================= */
/* CONSTANTES DU PROGRAMME                                                   */
/* ========================================================================= */
#define TAILLE_CHAINE 128 /* Taille maximale pour les textes (nom, adresse, maladie) */
#define TAILLE_MOIS 20    /* Taille maximale pour le nom du mois */
#define AGE_MIN 23        /* Âge minimum autorisé pour un patient */
#define AGE_MAX 100       /* Âge maximum autorisé pour un patient */

/* ========================================================================= */
/* STRUCTURES DE DONNÉES                                                     */
/* ========================================================================= */

/* Structure pour stocker la date de naissance d'un patient */
typedef struct {
    int jour;
    char mois[TAILLE_MOIS];
    int annee;
} Date;

/*
 * Structure principale : regroupe 5 tableaux dynamiques parallèles.
 * Le patient à l'indice i a son nom dans noms[i], son âge dans ages[i], etc.
 */
typedef struct {
    char **noms;     /* Tableau de noms et prénoms */
    int *ages;       /* Tableau des âges */
    char **adresses; /* Tableau des adresses */
    char **maladies; /* Tableau des maladies chroniques */
    Date *dates;     /* Tableau des dates de naissance */
    int nombre;      /* Nombre actuel de dossiers enregistrés */
    int capacite;    /* Taille maximale actuelle avant réallocation */
} BasePatients;

#endif
