#ifndef BASE_MEMOIRE_H
#define BASE_MEMOIRE_H

#include "patient.h"

/* ========================================================================= */
/* GESTION DE LA MÉMOIRE DYNAMIQUE                                           */
/* ========================================================================= */

/* Initialise les 5 tableaux dynamiques avec une capacité de départ */
void initialiserBase(BasePatients *base);

/* Double la capacité des 5 tableaux lorsqu'ils sont pleins */
void assurerCapacite(BasePatients *base);

/* Ajoute un dossier complet dans les 5 tableaux */
void ajouterDossierDansBase(BasePatients *base, const char *nom, int age,
                            const char *adresse, const char *maladie, Date date);

/* Libère les chaînes de tous les dossiers (garde les tableaux prêts) */
void viderDossiers(BasePatients *base);

/* Libère toute la mémoire de la base avant de quitter */
void libererBase(BasePatients *base);

#endif
