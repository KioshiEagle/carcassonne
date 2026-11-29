# État de l'art : Algorithmes d'Intelligence Artificielle pour Carcassonne

Pour notre implémentation de Carcassonne, nous avons étudié différentes approches. Le jeu représente un défi complexe pour une IA en raison du très grand nombre de combinaisons possibles à chaque tour (choix de la position, rotation de la tuile et placement du meeple).

Voici les algorithmes que nous avons analysés :

## 1. Algorithme Aléatoire (Random)
Cette approche consiste à générer tous les coups légaux possibles (position + rotation de la tuile + positionnement du meeple) et à en choisir un au hasard.
- **Avantages :** Extrêmement simple et rapide à implémenter. Sert d'excellente base pour tester la robustesse du moteur de jeu et valider que l'IA ne joue que des coups légaux.
- **Inconvénients :** L'IA ne marque des points que par chance.

## 2. Recherche Heuristique Simple (Glouton)
L'IA calcule le score de chaque coup possible à l'instant présent et choisit celui qui lui rapporte le plus de points immédiatement
- **Avantages :** Assez rapide car il n'explore pas en profondeur. Permet d'obtenir une IA fonctionnelle, capable de marquer des points.
- **Inconvénients :** Ne prévoit pas les coups à l'avance. Peut bloquer ses propres meeples.

## 3. Minimax avec Élagueur Alpha-Beta (et variantes Expectiminimax)
Minimax explore l'arbre des coups possibles sur plusieurs tours d'avance en supposant que l'adversaire joue de manière optimale.
- **Avantages :** Stratégie à long terme théoriquement excellente.
- **Inconvénients :** Temps de calcul beaucoup trop long, même pour 2 ou 3 de profondeur.

## 4. Monte-Carlo Tree Search (MCTS)
Le MCTS simule des milliers de fins de parties aléatoires à partir d'un état du plateau pour déterminer statistiquement le meilleur coup actuel.
- **Avantages :** Très adapté à Carcassonne. Ne nécessite que les règles du jeu.
- **Inconvénients :** Complexe a implementer et a optimiser.

## 5. Paranoid Alpha-Beta (si l'ordre des tuiles est connu)
Une variante de Minimax Alpha-Beta qui suppose que tous les adversaires jouent de manière **strictement hostile** . Dans un contexte où l'ordre des tuiles est connu, cette approche devient particulièrement efficace.
- **Fonctionnement :** Chaque joueur adverse est traité comme cherchant à minimiser le score du joueur courant, plutôt que de simplement maximiser son propre score.
- **Avantages :** 
  - Quand l'ordre des tuiles est fixe, le problème devient entièrement déterministe et explorable en profondeur.
  - Possibilité d'utiliser des techniques de cache.
  - Meilleure exploitabilité des élagages alpha-beta que MCTS.
- **Inconvénients :** 
  - Complexité exponentielle.
  - Nécessite que l'ordre des tuiles soit effectivement connu et reste inchangé.


---

## Choix retenu
Pour la réalisation finale de notre projet (branche `feature/ai`), **nous avons retenu trois approches :**
- **Random** : joueur de base pour tester la robustesse du jeu.
- **Greedy (Recherche Heuristique Simple)** : joueur "correct" qui marque des points.
- **Paranoid Alpha-Beta** : joueur stratégique optimisé quand l'ordre des tuiles est connu.

**Justification :**
- **Faisabilité et Temps :** Ces trois méthodes offrent un bon équilibre entre simplicité et performance, ce qui permet de respecter le cahier des charges et les délais.
- **Performance (C) :** Évaluer l'ensemble des coups légaux est très rapide en C. Cela garantit que même Paranoid Alpha-Beta joue dans un temps raisonnable en mode CLI ou SDL.
- **Périmètre du projet :** Avoir trois niveaux de difficulté permet de proposer une expérience de jeu variée, du joueur naïf au joueur hautement stratégique.