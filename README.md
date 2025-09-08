# Arcade

**Arcade est une borne d'arcade en C++ supportant plusieurs librairies graphiques (SDL2, SFML, NCURSES) et proposant des jeux tels que Snake et Minesweeper.**

---

## Table des matières

1. [Description](#description)
2. [Installation](#installation)
3. [Utilisation](#utilisation)
4. [Structure du projet](#structure-du-projet)
5. [Documentation pour développeurs](#documentation-pour-développeurs)

---

## Description

Le projet Arcade a été conçu pour offrir une expérience modulable et extensible. Son architecture repose sur un cœur qui charge dynamiquement des bibliothèques graphiques et des jeux, permettant ainsi d'ajouter facilement de nouvelles interfaces ou de nouveaux jeux.

---

## Installation

### Prérequis

- **Système d'exploitation :** Linux
- **Compilation :** g++ avec support C++17
- **Librairies externes :**
  - SDL2, SDL2_ttf (pour SDL2)
  - SFML (graphics, window, system)
  - ncurses (pour NCURSES)

### Cloner et compiler

```bash
git clone git@github.com:EpitechPromo2028/B-OOP-400-STG-4-1-arcade-aurelien.lamberger.git
cd B-OOP-400-STG-4-1-arcade-aurelien.lamberger
make
```

Cela génèrera l'exécutable `arcade` et les fichiers `.so` correspondant aux différents modules.

---

## Utilisation

Pour lancer Arcade, spécifiez la librairie graphique souhaitée. Par exemple, pour utiliser SFML :

```bash
./arcade ./lib/arcade_ncurses.so
```

### Navigation

- **Flèches Haut/Bas :** Sélection du jeu dans le menu.
- **Flèches Gauche/Droite :** Sélection de la librairie graphique le menu.
- **Espace :** Démarrer le jeu.
- **ESC :** Quitter.
- **N :** passer au jeu suivant.
- **P :** revenir au jeu précedent.
- **L :** passer à la librairie graphique suivante.
- **K :** revenir à la librairie graphique précedente.

---

## Structure du projet

- **/src/core :** Contient le cœur du projet ([ArcadeCore.cpp](src/core/ArcadeCore.cpp), [main.cpp](src/core/main.cpp)).
- **/src/lib/graphics :** Bibliothèques graphiques (SDL2, SFML, NCURSES).
- **/src/lib/games :** Jeux (Snake, Minesweeper).
- **/src/lib/menu :** Menu de sélection.
- **/include :** Interfaces [IGame](include/IGame.hpp) et [IGraphicLib](include/IGraphicLib.hpp).
- **Makefile :** Script de compilation.

---

## Documentation pour développeurs

Pour plus de détails sur la création de jeux fonctionnels avec Arcade, consultez le fichier [documentation.txt](documentation.txt).

## Remerciements

Développé avec amour en compagnie de Thibaud (GUI), Arthur (GUI), Aurélien (Network), Alexandre (Network), Pierre-Louis (IA), et moi même (IA).
