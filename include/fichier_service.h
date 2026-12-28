#ifndef FICHIER_SERVICE_H
#define FICHIER_SERVICE_H

#include "patient.h"

/* ========================================================================= */
/* SERVICE FICHIERS - PARTIE III (SAUVEGARDE ET CHARGEMENT)                  */
/* ========================================================================= */

/* 7. Enregistre tous les dossiers dans un fichier texte */
void sauvegarderDossiers(const BasePatients *base);

/* 8. Charge les dossiers depuis un fichier texte */
void chargerDossiers(BasePatients *base);

#endif
