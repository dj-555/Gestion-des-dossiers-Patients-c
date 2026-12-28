# Gestion des dossiers patients

Application en ligne de commande écrite en C pour créer et gérer des dossiers patients. Les dossiers sont conservés en mémoire pendant l'exécution et peuvent être sauvegardés dans un fichier texte.

## Fonctionnalités

- Créer un dossier patient avec nom, âge, adresse, maladie chronique et date de naissance.
- Afficher les dossiers enregistrés.
- Calculer l'âge moyen des patients.
- Trier les dossiers par âge décroissant.
- Rechercher un patient par nom et prénom, sans tenir compte de la casse.
- Supprimer un dossier.
- Sauvegarder les dossiers dans un fichier texte et les charger plus tard.

## Prérequis

- Un compilateur C compatible avec C11, comme GCC.
- GNU Make pour utiliser les commandes `make`.

## Compiler et lancer

Depuis la racine du projet :

```sh
make
make run
```

Pour compiler directement avec GCC :

```sh
gcc -Wall -Wextra -std=c11 -Iinclude src/main.c src/utils/utils.c src/core/base_memoire.c src/ui/affichage.c src/services/patient_service.c src/services/fichier_service.c -o main.exe
./main.exe
```

Sous Windows, lancez `main.exe` depuis PowerShell ou l'invite de commandes après compilation.

Pour supprimer le programme compilé :

```sh
make clean
```

## Utilisation

Suivez les choix affichés dans le menu. Pour enregistrer ou charger les dossiers, saisissez le nom ou le chemin du fichier texte demandé. Le format d'une ligne est :

```text
nom|age|adresse|maladie|jour|mois|annee
```

Les données personnelles enregistrées dans les fichiers de sauvegarde doivent être traitées avec précaution. Ne publiez pas de vrais dossiers patients dans ce dépôt.

