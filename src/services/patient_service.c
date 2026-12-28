#include "patient_service.h"

#include "affichage.h"
#include "base_memoire.h"
#include "utils.h"

#include <stdio.h>
#include <stdlib.h>

/* --- Fonctionnalités Partie I --- */

/* 1. Demande les informations à l'utilisateur et crée un nouveau dossier */
void creerDossier(BasePatients *base) {
    char nom[TAILLE_CHAINE];
    char adresse[TAILLE_CHAINE];
    char maladie[TAILLE_CHAINE];
    int age;
    Date date;

    printf("\nCréation d'un nouveau dossier\n");
    lireChaine("Saisissez le nom et le prénom de Patient : ", nom, TAILLE_CHAINE);
    age = lireEntierBorne("Saisissez son âge (entre 23 et 100) : ", AGE_MIN, AGE_MAX);
    lireChaine("Saisissez Adresse : ", adresse, TAILLE_CHAINE);
    lireChaine("Saisissez Maladie Chronique : ", maladie, TAILLE_CHAINE);
    date = lireDate("Saisissez Date de naissance (ex: 15 janvier 1973) : ");

    ajouterDossierDansBase(base, nom, age, adresse, maladie, date);
    printf("Le dossier a été créé !\n");
}

/* 2. Affiche tous les dossiers enregistrés sous forme de tableau */
void afficherDossiers(const BasePatients *base) {
    if (base->nombre == 0) {
        printf("\nAucun dossier patient enregistré.\n");
        return;
    }

    printf("\nListe des dossiers patients (%d) :\n", base->nombre);
    afficherEnteteTableau();
    for (int i = 0; i < base->nombre; i++) {
        afficherLigneDossier(base, i, i + 1);
    }
    printf("----------------------------------------------------------------------------------------------------\n");
}

/* 3. Calcule et affiche la moyenne des âges de tous les patients */
void calculerMoyenneAges(const BasePatients *base) {
    if (base->nombre == 0) {
        printf("\nAucun dossier patient enregistré pour calculer la moyenne.\n");
        return;
    }

    int somme = 0;
    for (int i = 0; i < base->nombre; i++) {
        somme += base->ages[i];
    }

    double moyenne = (double)somme / base->nombre;
    printf("\nLa moyenne des âges des patients est : %.2f ans\n", moyenne);
}

/* Échange deux dossiers aux positions i et j dans les 5 tableaux (interne) */
static void echangerDossiers(BasePatients *base, int i, int j) {
    char *tmpNom = base->noms[i];
    base->noms[i] = base->noms[j];
    base->noms[j] = tmpNom;

    int tmpAge = base->ages[i];
    base->ages[i] = base->ages[j];
    base->ages[j] = tmpAge;

    char *tmpAdresse = base->adresses[i];
    base->adresses[i] = base->adresses[j];
    base->adresses[j] = tmpAdresse;

    char *tmpMaladie = base->maladies[i];
    base->maladies[i] = base->maladies[j];
    base->maladies[j] = tmpMaladie;

    Date tmpDate = base->dates[i];
    base->dates[i] = base->dates[j];
    base->dates[j] = tmpDate;
}

/* 4. Trie les dossiers du plus âgé au plus jeune (tri à bulles) puis affiche */
void trierDossiersParAge(BasePatients *base) {
    if (base->nombre == 0) {
        printf("\nAucun dossier patient à trier.\n");
        return;
    }

    for (int i = 0; i < base->nombre - 1; i++) {
        for (int j = 0; j < base->nombre - i - 1; j++) {
            if (base->ages[j] < base->ages[j + 1]) {
                echangerDossiers(base, j, j + 1);
            }
        }
    }

    printf("\nDossiers triés par âge décroissant :\n");
    afficherDossiers(base);
}

/* --- Fonctionnalités Partie II --- */

/* 5. Recherche un patient par son nom et prénom (sans tenir compte des majuscules) */
void rechercherDossier(const BasePatients *base) {
    if (base->nombre == 0) {
        printf("\nAucun dossier patient enregistré.\n");
        return;
    }

    char nomRecherche[TAILLE_CHAINE];
    printf("\nRecherche de dossier\n");
    lireChaine("Saisissez le nom de Patient à rechercher dans les dossiers : ",
               nomRecherche, TAILLE_CHAINE);

    int trouve = 0;
    for (int i = 0; i < base->nombre; i++) {
        if (comparerSansCasse(base->noms[i], nomRecherche) == 0) {
            if (!trouve) {
                printf("Résultat de la recherche :\n");
                afficherEnteteTableau();
            }
            afficherLigneDossier(base, i, i + 1);
            trouve = 1;
        }
    }

    if (trouve) {
        printf("----------------------------------------------------------------------------------------------------\n");
    } else {
        printf("Il n'y a pas de dossier pour le nom recherché : %s\n", nomRecherche);
    }
}

/* 6. Supprime un dossier à partir de son numéro dans le tableau (1 à nombre) */
void supprimerDossier(BasePatients *base) {
    if (base->nombre == 0) {
        printf("\nAucun dossier patient à supprimer.\n");
        return;
    }

    char ligne[64];
    int numero;
    char reste;

    printf("\nSuppression d'un dossier\n");
    printf("Saisissez le numéro du dossier à supprimer : ");
    if (fgets(ligne, sizeof(ligne), stdin) == NULL || sscanf(ligne, " %d %c", &numero, &reste) != 1) {
        printf("Erreur : numéro invalide.\n");
        return;
    }

    if (numero < 1 || numero > base->nombre) {
        printf("Erreur : Il n'y a pas de dossier portant le numéro %d !\n", numero);
        return;
    }

    /* Libère la mémoire des textes du dossier supprimé */
    int idx = numero - 1;
    free(base->noms[idx]);
    free(base->adresses[idx]);
    free(base->maladies[idx]);

    /* Décale tous les dossiers suivants d'une case vers la gauche */
    for (int i = idx; i < base->nombre - 1; i++) {
        base->noms[i] = base->noms[i + 1];
        base->ages[i] = base->ages[i + 1];
        base->adresses[i] = base->adresses[i + 1];
        base->maladies[i] = base->maladies[i + 1];
        base->dates[i] = base->dates[i + 1];
    }
    base->nombre--;
    printf("Le dossier numéro %d a été supprimé.\n", numero);
}
