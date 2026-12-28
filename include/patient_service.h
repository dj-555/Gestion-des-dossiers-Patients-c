#ifndef PATIENT_SERVICE_H
#define PATIENT_SERVICE_H

#include "patient.h"

/* ========================================================================= */
/* SERVICE PATIENTS - PARTIE I & PARTIE II                                   */
/* ========================================================================= */

/* 1. Crée un nouveau dossier patient via saisie utilisateur */
void creerDossier(BasePatients *base);

/* 2. Affiche tous les dossiers enregistrés */
void afficherDossiers(const BasePatients *base);

/* 3. Calcule et affiche la moyenne des âges */
void calculerMoyenneAges(const BasePatients *base);

/* 4. Trie les dossiers par âge décroissant puis les affiche */
void trierDossiersParAge(BasePatients *base);

/* 5. Recherche un dossier par nom et prénom (insensible à la casse) */
void rechercherDossier(const BasePatients *base);

/* 6. Supprime un dossier à partir de son numéro (1..nombre) */
void supprimerDossier(BasePatients *base);

#endif
