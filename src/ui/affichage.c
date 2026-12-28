#include "affichage.h"

#include <stdio.h>

/* Affiche la liste des actions disponibles à l'utilisateur */
void afficherMenu(void) {
    printf("\nQue voulez-vous faire :\n");
    printf("c) Créer un nouveau dossier\n");
    printf("a) Afficher tous les dossiers\n");
    printf("m) Calculer la moyenne des âges des patients\n");
    printf("t) Trier les patients par âge décroissant\n");
    printf("r) Rechercher un dossier\n");
    printf("s) Supprimer un dossier\n");
    printf("e) Enregistrer (sauvegarder) les dossiers dans un fichier texte\n");
    printf("l) Charger les dossiers depuis un fichier texte\n");
    printf("q) Quitter le programme\n");
}

/* Affiche la ligne de séparation et les titres des colonnes */
void afficherEnteteTableau(void) {
    printf("----------------------------------------------------------------------------------------------------\n");
    printf("| %-3s | %-20s | %-4s | %-25s | %-18s | %-18s |\n",
           "No", "NOM ET PRENOM", "AGE", "Adresse", "Maladie Chronique", "Date Naissance");
    printf("----------------------------------------------------------------------------------------------------\n");
}

/* Affiche une ligne du tableau pour le dossier à l'indice idx */
void afficherLigneDossier(const BasePatients *base, int idx, int numero) {
    char dateStr[40];
    snprintf(dateStr, sizeof(dateStr), "%d %s %d",
             base->dates[idx].jour, base->dates[idx].mois, base->dates[idx].annee);

    printf("| %-3d | %-20s | %-4d | %-25s | %-18s | %-18s |\n",
           numero, base->noms[idx], base->ages[idx],
           base->adresses[idx], base->maladies[idx], dateStr);
}
