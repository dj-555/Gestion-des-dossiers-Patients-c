#include "utils.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>

/* Vide les caractères restants dans le clavier (stdin) jusqu'à la fin de ligne */
void viderTampon(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

/* Supprime les espaces au début et à la fin d'une chaîne de caractères */
void nettoyerEspaces(char *chaine) {
    size_t len = strlen(chaine);
    while (len > 0 && isspace((unsigned char)chaine[len - 1])) {
        chaine[--len] = '\0';
    }

    size_t debut = 0;
    while (chaine[debut] != '\0' && isspace((unsigned char)chaine[debut])) {
        debut++;
    }
    if (debut > 0) {
        memmove(chaine, chaine + debut, len - debut + 1);
    }
}

/* Lit un texte non vide et sans le caractère '|' (utilisé pour la sauvegarde) */
void lireChaine(const char *invite, char *dest, int taille) {
    while (1) {
        printf("%s", invite);
        if (fgets(dest, taille, stdin) == NULL) {
            dest[0] = '\0';
            return;
        }

        /* Enlève le saut de ligne '\n' ou vide le tampon si la saisie était trop longue */
        size_t len = strlen(dest);
        if (len > 0 && dest[len - 1] == '\n') {
            dest[len - 1] = '\0';
        } else {
            viderTampon();
        }

        nettoyerEspaces(dest);

        if (strlen(dest) == 0) {
            printf("Erreur : la saisie ne peut pas être vide.\n");
        } else if (strchr(dest, '|') != NULL) {
            printf("Erreur : le caractère '|' est interdit.\n");
        } else {
            return;
        }
    }
}

/* Lit un nombre entier valide compris entre min et max */
int lireEntierBorne(const char *invite, int min, int max) {
    char ligne[64];
    int valeur;
    char reste;

    while (1) {
        printf("%s", invite);
        if (fgets(ligne, sizeof(ligne), stdin) == NULL) {
            return min;
        }
        /* sscanf == 1 vérifie qu'il y a bien un seul entier et rien d'autre après */
        if (sscanf(ligne, " %d %c", &valeur, &reste) == 1 && valeur >= min && valeur <= max) {
            return valeur;
        }
        printf("Erreur : veuillez saisir un entier entre %d et %d.\n", min, max);
    }
}

/* Lit une date de naissance au format "jour mois année" (ex: 15 janvier 1973) */
Date lireDate(const char *invite) {
    char ligne[128];
    char reste;
    Date d;

    while (1) {
        printf("%s", invite);
        if (fgets(ligne, sizeof(ligne), stdin) == NULL) {
            d.jour = 1;
            strcpy(d.mois, "janvier");
            d.annee = 1970;
            return d;
        }
        /* Vérifie exactement 3 éléments (jour, mois, année) et aucun texte en trop */
        if (sscanf(ligne, " %d %19s %d %c", &d.jour, d.mois, &d.annee, &reste) == 3 &&
            d.jour >= 1 && d.jour <= 31 && d.annee >= 1900 && d.annee <= 2027) {
            return d;
        }
        printf("Erreur : format invalide. Exemple attendu : 15 janvier 1973\n");
    }
}

/* Compare deux chaînes sans tenir compte des majuscules/minuscules */
int comparerSansCasse(const char *a, const char *b) {
    while (*a && *b) {
        int diff = tolower((unsigned char)*a) - tolower((unsigned char)*b);
        if (diff != 0) {
            return diff;
        }
        a++;
        b++;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}
