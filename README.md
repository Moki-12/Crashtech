# PROJET CRASHTECH 🚗


## Table des matières

- [Introduction](#introduction)
- [Fonctionnalités](#fonctionnalités)
- [Guide d'installation](#guide-dinstallation)
- [Utilisation](#utilisation)
- [Structure du Projet](#structure-du-projet)
- [Auteurs](#auteurs)

## Introduction

CrashTech est un programme en langage C qui permet d'observer des statistiques sur les accidents de la route survenus en France entre 2005 et 2024. Les données sont réelles et proviennent de l'Observatoire National de la Sécurité Routière.
Le programme lit ce fichier, range les données dans une structure adaptée à chaque besoin, puis propose à l'utilisateur un menu interactif pour consulter les résultats. Ce projet a pour objectif de mettre en pratique la manipulation des fichiers et des structures de données (tableau statique, liste chaînée, arbre AVL).

## Fonctionnalités

Le programme se lance avec un **mode** et un **fichier de données**. Trois modes sont disponibles, chacun utilisant une structure de données différente.

### `YEAR_DATA` : statistiques par année (tableau statique)

Pour chaque année de 2005 à 2024, le programme donne le nombre d'accidents et le nombre de victimes selon la gravité. L'utilisateur choisit l'année à consulter via un menu, autant de fois qu'il le souhaite.

### `AGE_DATA` : statistiques par âge (liste chaînée)

Pour chaque âge, le programme affiche une pyramide des âges en pourcentages. L'utilisateur choisit : 

### `CRASH_DATA` : recherche d'un accident (AVL)

L'utilisateur donne une année et un identifiant d'accident. Le programme affiche le récapitulatif de l'accident : la liste de ses véhicules avec leur motif de trajet, et pour chaque véhicule la liste de ses victimes.


## Guide d'installation

**Prérequis** : un compilateur `gcc` et l'outil `make` (Linux, macOS, WSL ou MSYS2 sous Windows).

```bash
# Clonez le dépôt
git clone https://github.com/Moki-12/Crashtech.git

# Accédez au répertoire
cd Crashtech

# Compilez le projet
make

# Exécutez le programme
./crashTech <MODE> <fichier.csv>
```

## Utilisation

Le fichier de données doit être indiqué en deuxième argument.

```bash
./crashTech YEAR_DATA data.csv
./crashTech AGE_DATA data.csv
./crashTech CRASH_DATA data.csv
```

## Structure du Projet

```text
├── include/
│   ├── lire_fichier.h
│   ├── year_data.h
│   ├── age_data.h
│   └── crash_data.h
├── src/
│   ├── main.c
│   ├── lire_fichier.c
│   ├── year_data.c
│   ├── age_data.c
│   └── crash_data.c
├── Makefile
├── README.md
└── Rapport_CrashTech.pdf
```

## Auteurs

```markdown
- Raphaël Yoyote
- Marine Pace
- Saghina Robert
```
