# Bilan de Projet (Post-Mortem)

## Ce qui s'est bien passé
- **Collaboration à 4 :** On a réussi à bien travailler ensemble comme nous nous connaissions déjà et avions fait le premier PPII ensemble. De plus avec l'architecture mise en place et les différentes branches nous avons réussi à bien paralléliser le travail et le rendre moins interdépendant. Les conflits lors des fusions (merges) ont été limités par une bonne communication.
- **Répartition des tâches :** Chacun ayant des envies différentes la répartition fut simple et chacun a pu s'approprier une grande partie du jeu :l'IA et le scoring pour Roman, la logique de placement pour Samuel, la gestion des meeples pour Marius, et la structure de données ainsi que la SDL pour Jean-Charles.
- **Moteur de jeu robuste :** L'architecture séparant le modèle de l'affichage nous a permis de développer l'IA et la SDL en parallèle sans interférences.

## Difficultés rencontrées
- **Intégration des sous-systèmes :** Faire communiquer la logique de validation des tuiles (Samuel/Jean-Charles) avec l'attribution des Meeples (Marius) et le calcul dynamique du score (Roman) a demandé pas mal d'ajustements a la fin du projet.
- **L'interface graphique (SDL) :** Gérer correctement les événements de la souris pour placer une tuile ou un meeple sur une grille virtuelle (avec possibilité de défilement) était plus complexe que l'affichage en mode terminal.
- **Calcul des majorités :** L'algorithme pour déterminer qui contrôle une ville fusionnée a pris plus de temps que prévu.

## Améliorations possibles
- Ajouter diverses extensions pour prolonger les parties (comme Auberges et Cathédrales).
- Optimiser davantage l'IA pour qu'elle puisse calculer plus profondément l'arbre des coups possibles (via un Minimax élagué) sans ralentir la partie.
- Ajouter des animations fluides lors de la complétion d'une ville ou d'une abbaye dans la version SDL.

## Conclusion
Ce projet nous a permis de nous améliorer en C et en gestion de mémoire que ce soit pour éviter les memory leak ou les double free. Il nous a également permis de découvrir le monde du jeu vidéo et des interfaces graphiques avec les contraintes associés. Le jeu est jouable et le cahier des charges et remplis.
