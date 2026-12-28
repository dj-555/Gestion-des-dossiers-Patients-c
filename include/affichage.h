#ifndef AFFICHAGE_H
#define AFFICHAGE_H

#include "patient.h"

/* ========================================================================= */
/* FONCTIONS D'AFFICHAGE (MENU ET TABLEAU)                                   */
/* ========================================================================= */

/* Affiche le menu principal des actions */
void afficherMenu(void);

/* Affiche l'en-tête du tableau des dossiers */
void afficherEnteteTableau(void);

/* Affiche une ligne du tableau pour le dossier à l'indice idx */
void afficherLigneDossier(const BasePatients *base, int idx, int numero);

#endif
