#include "affichage.h"
#include "base_memoire.h"
#include "fichier_service.h"
#include "patient.h"
#include "patient_service.h"

#include <ctype.h>
#include <stdio.h>

#ifdef _WIN32
#include <windows.h>
#endif

/* ========================================================================= */
/* POINT D'ENTRÉE PRINCIPAL (MAIN)                                           */
/* ========================================================================= */

int main(void) {
#ifdef _WIN32
    /* Active l'affichage des accents UTF-8 dans la console Windows */
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    BasePatients base;
    initialiserBase(&base);

    printf("Bienvenue dans le programme de gestion de dossiers patients.\n");

    char choixLigne[32];
    char choix = '\0';

    /* Boucle principale du menu jusqu'à ce que l'utilisateur choisisse 'q' */
    do {
        afficherMenu();
        printf("Saisissez la lettre de l'action à effectuer et appuyez sur ENTRÉE : ");
        if (fgets(choixLigne, sizeof(choixLigne), stdin) == NULL) {
            break;
        }

        /* Récupère la première lettre tapée (en minuscule) */
        choix = '\0';
        for (int i = 0; choixLigne[i] != '\0'; i++) {
            if (!isspace((unsigned char)choixLigne[i])) {
                choix = (char)tolower((unsigned char)choixLigne[i]);
                break;
            }
        }

        switch (choix) {
            case 'c':
                creerDossier(&base);
                break;
            case 'a':
                afficherDossiers(&base);
                break;
            case 'm':
                calculerMoyenneAges(&base);
                break;
            case 't':
                trierDossiersParAge(&base);
                break;
            case 'r':
                rechercherDossier(&base);
                break;
            case 's':
                supprimerDossier(&base);
                break;
            case 'e':
                sauvegarderDossiers(&base);
                break;
            case 'l':
                chargerDossiers(&base);
                break;
            case 'q':
                printf("Terminaison du programme. Au revoir !\n");
                break;
            default:
                printf("Choix invalide. Veuillez réessayer.\n");
                break;
        }
    } while (choix != 'q');

    /* Libère toute la mémoire avant de fermer le programme */
    libererBase(&base);
    return 0;
}
