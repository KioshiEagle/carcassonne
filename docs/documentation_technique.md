# Documentation Technique Globale

Présentation de l'architecture, les principales structures de données et choix techniques fait durant le développement.


## 1. Architecture globale (MVC)
Pour une meilleure séparation et pour se conformer au consigne donnée nous sommes partis sur un modèle MVC :
- **Modèle (Core / Moteur de jeu) :** Gère les règles, le plateau, les tuiles, l'IA et les scores. Totalement indépendant des bibliothèques d'affichage.
- **Vue (Display / SDL) :** S'occupe du rendu visuel et de l'interaction avec l'utilisateur.
- **Contrôleur (Main script) :** Fait le pont entre la vue et le modèle, initialise les paramètres (`feature/game_params`) et lance le jeu.

## 2. Structures de Données principales

### Les Tuiles (`Tile`)
Les tuiles sont des structures avec comme attribut des id, orientation, matrice des bords avec les types de zone.

### Le Plateau (`Board`)
Les joueurs pouvant aller dans toute les directions la structure de donnée pour le plateau a soulevé deux approches : 
1. **Un graphe dynamique** (allocation dynamique des tuiles avec des pointeurs `nord`, `sud`, `est`, `ouest`).
2. **Une grille 2D pré-allouée statiquement** ou réallouée dynamiquement avec des offsets.

Nous avons choisi la grille 2D (avec l'utilisation de la formule y*hauteurcolonne + x pour se ramener finalement a une grille 1D) et d'une taille suffisamment grande, 2 fois le nombre de tuiles en largeur et en hauteur. Cela simplifie la navigation et la gestion des bords adjacents pour une consommation mémoire au final relativement faible.

### Les Joueurs et Meeples
La structure `Player` contient le nom, le score actuel, et le nombre de meeples restants.
Chaque meeple placé sur le plateau retient ses coordonnées (X, Y) et le segment de la tuile sur lequel il est.

## 3. Algorithmes critiques

### Validation d'un placement
Lorsqu'un joueur (ou l'IA) souhaite poser une tuile aux coordonnées (X, Y), le moteur :
1. Vérifie que la case est vide.
2. Vérifie qu'au moins une case adjacente (N, S, E, O) contient une tuile.
3. Pour chaque voisine existante, compare le type du bord en contact. Si un seul diffère (ex: VILLE contre PRE), le placement est rejeté.

### Calcul du score et fermeture des zones 
C'est l'algorithme le plus complexe du projet. Pour vérifier si une ville ou un chemin est fermé suite à la pose d'une tuile, nous utilisons un algorithme de type **Parcours en Profondeur (DFS)** :
- En partant de la tuile nouvellement posée, le DFS explore récursivement toutes les tuiles adjacentes reliées par la même ville/chemin.
- Si le parcours rencontre un "bord de tuile" qui n'est connecté à aucune autre tuile, la zone n'est pas fermée.
- Si le parcours s'arrête sans rencontrer de tuile vide, la zone est fermée. Les points sont calculés en comptant les tuiles explorées (et les boucliers), et les meeples présents dans la zone sont rendus à leurs propriétaires selon la règle de la majorité.

## 4. Interaction avec l'IA
L'API interne du moteur de jeu expose des fonctions comme `get_legal_moves(board, current_tile)` qui renvoie une liste de tous les placements valides. L'IA parcourt cette liste, utilise une heuristique pour évaluer les points potentiels, puis joue le coup gagnant sans intervenir sur la boucle événementielle SDL.

## 5. Interface Graphique SDL
L'interface maintient un système de caméra virtuelle (X, Y, Zoom).
- Les coordonnées de la souris (pixels) sont converties en coordonnées du plateau (grille) via un calcul de translation et mise à l'échelle.
- Les ressources (images des tuiles en `.png`) sont chargées une seule fois en mémoire vidéo (Textures SDL) au lancement du programme pour optimiser les performances.

## 6. Tests et Fiabilité
Un ensemble de test est présent dans le dossier test et est éxécuté avec un make test pour s'assurer du fonctionnement du code.