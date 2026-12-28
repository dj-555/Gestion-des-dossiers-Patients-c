#include "fichier_service.h"

#include "base_memoire.h"
#include "utils.h"

#include <stdio.h>

/* 7. Enregistre tous les dossiers dans un fichier texte (séparateur '|') */
void sauvegarderDossiers(const BasePatients *base) {
    if (base->nombre == 0) {
        printf("\nAucun dossier à sauvegarder.\n");
        return;
    }

    char nomFichier[TAILLE_CHAINE];
    printf("\nSauvegarde des dossiers\n");
    lireChaine("Saisissez le nom du fichier de sauvegarde (ex: patients.txt) : ",
               nomFichier, TAILLE_CHAINE);

    FILE *f = fopen(nomFichier, "w");
    if (f == NULL) {
        printf("Erreur : impossible d'ouvrir le fichier '%s' en écriture.\n", nomFichier);
        return;
    }

    /* Format d'une ligne : nom|age|adresse|maladie|jour|mois|annee */
    for (int i = 0; i < base->nombre; i++) {
        fprintf(f, "%s|%d|%s|%s|%d|%s|%d\n",
                base->noms[i],
                base->ages[i],
                base->adresses[i],
                base->maladies[i],
                base->dates[i].jour,
                base->dates[i].mois,
                base->dates[i].annee);
    }

    fclose(f);
    printf("%d dossier(s) sauvegardé(s) dans '%s'.\n", base->nombre, nomFichier);
}

/* 8. Charge les dossiers depuis un fichier texte en remplaçant ceux en mémoire */
void chargerDossiers(BasePatients *base) {
    char nomFichier[TAILLE_CHAINE];
    printf("\nChargement des dossiers\n");
    lireChaine("Saisissez le nom du fichier à charger (ex: patients.txt) : ",
               nomFichier, TAILLE_CHAINE);

    FILE *f = fopen(nomFichier, "r");
    if (f == NULL) {
        printf("Erreur : impossible d'ouvrir le fichier '%s'.\n", nomFichier);
        return;
    }

    /* Vide les anciens dossiers en mémoire avant de charger les nouveaux */
    viderDossiers(base);

    char ligne[512];
    int charges = 0;
    while (fgets(ligne, sizeof(ligne), f) != NULL) {
        char nom[TAILLE_CHAINE];
        char adresse[TAILLE_CHAINE];
        char maladie[TAILLE_CHAINE];
        int age;
        Date d;

        if (sscanf(ligne, " %127[^|]|%d|%127[^|]|%127[^|]|%d|%19[^|]|%d",
                   nom, &age, adresse, maladie, &d.jour, d.mois, &d.annee) == 7) {
            if (age >= AGE_MIN && age <= AGE_MAX &&
                d.jour >= 1 && d.jour <= 31 &&
                d.annee >= 1900 && d.annee <= 2027) {
                ajouterDossierDansBase(base, nom, age, adresse, maladie, d);
                charges++;
            }
        }
    }

    fclose(f);
    printf("%d dossier(s) chargé(s) depuis '%s'.\n", charges, nomFichier);
}
