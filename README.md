# Carcassonne en C

Une implémentation complète du jeu de plateau **Carcassonne** en C, jouable dans le terminal (ncurses) ou en interface graphique (SDL2), contre des humains ou des IA de trois niveaux.

![Partie SDL entre l'IA max^n (rouge) et l'IA gloutonne (bleu)](docs/screenshot.png)

## Fonctionnalités

- **Règles de base complètes** : pose des tuiles avec vérification des bords, meeples, routes, villes (avec blasons), abbayes, décompte en cours et en fin de partie.
- **Extension des paysans et des prés** : décompte des champs en fin de partie.
- **Deux interfaces** sur le même moteur :
  - terminal (ncurses) ;
  - graphique (SDL2), avec une caméra déplaçable et du zoom.
- **Joueurs virtuels** de trois niveaux :
  - `0` aléatoire ;
  - `1` glouton, qui joue le meilleur score immédiat ;
  - `2` **max^n**, une recherche multijoueur dont on choisit la profondeur.
- **Parties reproductibles** grâce à une graine (`--seed`).
- **Tests unitaires** du moteur (tuiles, plateau, scoring, IA).

## Installation

Il vous faut un compilateur C (clang), `make`, `pkg-config`, SDL2, SDL2_image, SDL2_ttf et ncurses.

```bash
make req     # installe les dépendances (Homebrew sur macOS, apt sur Debian/Ubuntu)
make         # compile bin/carcassonne
make test    # compile et lance les tests
```

`make DEBUG=1` compile avec AddressSanitizer, pour chasser les fuites et les accès mémoire invalides.

## Utilisation

```bash
make sdl                     # partie graphique, 2 joueurs
make cli                     # partie en terminal

./bin/carcassonne --mode sdl --players 4 --ai 2 --levels 1 2 --seed 42
./bin/carcassonne -m cli -p 3 -a 1 -l 2 -d 3
```

| Option | Court | Défaut | Description |
|---|:---:|:---:|---|
| `--mode MODE` | `-m` | `sdl` | `cli` ou `sdl` |
| `--players N` | `-p` | 2 | Nombre de joueurs (2 à 5) |
| `--ai N` | `-a` | 0 | Nombre d'IA parmi les joueurs (elles jouent après les humains) |
| `--levels L1 …` | `-l` | 1 | Niveau de chaque IA : 0 aléatoire, 1 glouton, 2 max^n |
| `--depth N` | `-d` | 2 | Profondeur de recherche de l'IA max^n |
| `--seed N` | `-s` | aléatoire | Graine de la partie |
| `--max-turns N` | `-t` | illimité | Limite de tours |
| `--help` | `-h` | | Affiche l'aide |

## Architecture

```
src/
├── core/   moteur de jeu : tuiles, plateau, joueurs, règles, scoring (aucune dépendance d'affichage)
├── ia/     joueurs virtuels : aléatoire, glouton, max^n
├── ui/     interfaces ncurses et SDL, boucle de jeu
└── main.c  lecture des options et choix de l'interface
```

- **Plateau** : une grille 2D aplatie en tableau 1D, deux fois plus large et plus haute que le nombre de tuiles, ce qui permet de jouer dans toutes les directions sans réallocation.
- **Fermeture des zones** : un parcours en profondeur (DFS) part de la tuile posée et suit la route, la ville ou le pré. La zone est complète si aucun bord ouvert n'est rencontré. On calcule alors les points et on rend les meeples selon la règle de la majorité.
- **IA** : le moteur génère tous les coups légaux (position × rotation × meeple), puis chaque niveau les évalue à sa façon. Le max^n simule les coups sur une copie de l'état de la partie.

Pour aller plus loin, voir [docs/documentation_technique.md](docs/documentation_technique.md) et [docs/etat_art_ia.md](docs/etat_art_ia.md).

## Limites connues

- Les animations SDL (glissement des tuiles) ne sont pas implémentées.
- Le max^n devient lent au-delà d'une profondeur de 2 ou 3.

## Contexte

Ce jeu est un projet d'équipe de 1re année d'école d'ingénieurs (TELECOM Nancy, module PPII2, 2026), réalisé à quatre :

- **Jean-Charles Vente** : structures de données et interface SDL
- **Roman Radice** : IA et scoring
- **Samuel Berthoule** : logique de placement
- **Marius Trioux** : gestion des meeples

Les comptes rendus de gestion de projet (planification, réunions, bilan) se trouvent dans [docs/](docs/).

Des outils d'IA ont servi à poser des questions et à se documenter, notamment pour le squelette du Makefile et les concepts d'affichage. Le code métier a été écrit par l'équipe.

## Licence et crédits

Le code est sous licence [MIT](LICENSE).

Ce projet est une **réalisation de fans, non officielle**, sans lien avec Hans im Glück ou ses éditeurs. *Carcassonne* est une marque déposée de Hans im Glück. Les illustrations des tuiles (`assets/tuiles/`) appartiennent à leurs ayants droit et **ne sont pas couvertes par la licence MIT**. La police Lobster (`assets/lobster.ttf`) est distribuée sous licence SIL Open Font License.

Sources : [WikiCarpedia](https://wikicarpedia.com/) pour les règles et les tuiles, [wiki libSDL](https://wiki.libsdl.org/).
