#ifndef UTILS_H
#define UTILS_H

#include "patient.h"

/* ========================================================================= */
/* FONCTIONS UTILITAIRES (SAISIE ET COMPARAISON)                             */
/* ========================================================================= */

/* Vide le tampon clavier (stdin) jusqu'à la fin de ligne */
void viderTampon(void);

/* Supprime les espaces au début et à la fin d'une chaîne */
void nettoyerEspaces(char *chaine);

/* Lit une chaîne non vide et sans le caractère '|' */
void lireChaine(const char *invite, char *dest, int taille);

/* Lit un entier valide compris entre min et max */
int lireEntierBorne(const char *invite, int min, int max);

/* Lit une date au format "jour mois année" (ex: 15 janvier 1973) */
Date lireDate(const char *invite);

/* Compare deux chaînes sans tenir compte des majuscules/minuscules */
int comparerSansCasse(const char *a, const char *b);

#endif
