# Compte-rendu de Réunion : Logique CLI et Ncurses

**Date & Heure :** 28/04/2026 | 16h00 - 16h45  
**Présents :** Samuel, Roman, Jean-Charles, Marius  

## Contexte & Ordre du jour

Le jeu de base fonctionne : on peut déjà poser des tuiles en tapant du texte dans la console. Cependant, cet affichage textuel est trop limité et rend la partie difficile à suivre. De plus, le calcul des points (pour les routes et les villes) comporte encore plusieurs bugs importants à corriger.


### Sujets abordés (Ordre du jour)
1. **Rendre le jeu plus lisible :** Étudier le passage vers un affichage amélioré dans le terminal grâce à la bibliothèque **Ncurses**.
2. **Corriger les bugs urgents :** Résoudre les problèmes de calcul des scores et de détection des meeples sur les tuiles.
3. **Planifier la suite :** Organiser le travail pour finir le décompte des points (notamment pour les abbayes) d'ici début mai.

---

## Discussions & Décisions

### 1. Amélioration de l'affichage du jeu (Passage à Ncurses)
* **Situation actuelle :** Le jeu fonctionne pour le moment en mode texte basique dans le terminal (CLI).
* **Problème d'ergonomie :** Il est très difficile pour le joueur de voir où sont précisément placés ses pions (Meeples), en particulier sur le côté gauche (l'Ouest) de la tuile. L'affichage en texte brut montre ses limites.
* **Décision :** Développer une interface visuelle plus propre dans le terminal grâce à la bibliothèque **Ncurses** (`ncurses_display.c`). Cela permettra d'avoir un affichage structuré, plus lisible et agréable pour les joueurs.

### 2. Correction des bugs sur les scores et les pions
* **Bug sur le calcul des points des routes :** Roman a découvert que les points d'une même route étaient comptés deux fois par erreur.
* **Bug de détection à l'Ouest (WEST) :** Les pions posés sur le côté Ouest des routes et des villes n'étaient pas détectés par le jeu, ce qui bloquait la logique de la partie.
* **Solutions validées :**
  * Corriger les règles de calcul pour que les scores des routes et des villes (avec leurs bonus de boucliers) soient parfaitement exacts.
  * Écrire des fonctions de sécurité pour vérifier automatiquement si un joueur a le droit de poser un pion à un endroit (si la zone n'est pas déjà occupée par un autre joueur).

---

## Plan d'action (Tâches à faire)

| Action / Tâche | Échéance |
| :--- | :--- |
| **Corriger le doublon de score sur les routes** | Immédiat |
| **Développer les fonctions de vérification pour la pose des pions (Meeples)** | Fin avril |
| **Corriger le bug de détection à l'Ouest (WEST) et les fuites mémoire** | Fin avril |
| **Finaliser la détection et le score de complétion des Abbayes** | Début mai |
| **Développer le calcul final des scores (fin de partie) et des Champs** | Début mai |

---

**Prochaine étape du projet :** Validation complète du moteur de score en mode console debug, puis transition vers le prototype graphique SDL (Phase 5).
