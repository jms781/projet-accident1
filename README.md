# Crash Tech

Crash Tech est un programme d'analyse de statistiques sur les accidents de la route survenus en France entre 2005 et 2024.

Le but du programme est de filtrer, ranger et traiter un fichier de données au format `.csv` afin d'afficher les statistiques demandées par l'utilisateur.

Le projet a été réalisé avec plusieurs fichiers séparés afin de rendre le code plus clair et  plus organisé.

## Principe du programme

Lors de son exécution, le programme prend obligatoirement deux arguments en ligne de commande :

1. Le mode de traitement souhaité (`YEAR_DATA`, `AGE_DATA` ou `CRASH_DATA`).
2. Le fichier `.csv` (`nom_fichier`).

## Les modes disponibles

Le programme propose trois modes de traitement :

- **YEAR_DATA** (tableau statique) :
  - Stocke les statistiques pour chaque année entre 2005 et 2024.
  - Permet de consulter via un menu le nombre total d'accidents et le nombre de victimes par gravité (indemne, tué, blessé grave, blessé léger) pour l'année choisie.

- **AGE_DATA** (liste chaînée) :
  - Stocke les statistiques par âge dans une liste chaînée.
  - Affiche un pourcentages par âge selon le type d'usager (conducteur, passager, piéton) ou le genre qui sera choisi par l'utilisateur avec des filtres.

- **CRASH_DATA** (arbre AVL) :
  - Stocke chaque accident dans un arbre AVL (trié par année et `id_acc`), contenant une liste chaînée des véhicules impliqués et une liste chaînée des victimes associées à chaque véhicule.
  - Permet de rechercher un accident précis via son année et son `id_acc` pour obtenir son récapitulatif complet.

## Compilation

Pour compiler le programme et générer l'exécutable `exe` :

    make

## Exécution

Pour lancer le programme selon le mode souhaité :

Mode YEAR_DATA :

    ./exe YEAR_DATA nom_fichier

Mode AGE_DATA :

    ./exe AGE_DATA nom_fichier

Mode CRASH_DATA  :

    ./exe CRASH_DATA nom_fichier

## Nettoyage

Supprimer les fichiers objets (`.o`) et l'exécutable `exe` :

    make clean

