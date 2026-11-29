# Compte-rendu de Réunion : Le "Sprint" Final SDL

**Date & Heure :** 24/05/2026 | 10h00 - 11h00  
**Présents :** Samuel, Roman, Jean-Charles, Marius

## Contexte & Ordre du jour

La date de rendu final approche (29 mai). L'Intelligence Artificielle est désormais fonctionnelle et optimisée pour le jeu multi-joueurs, prête à être fusionnée. L'urgence absolue est maintenant de finaliser l'interface graphique en (SDL) afin de rendre le jeu entièrement visuel et interactif avant la date limite.

### Sujets abordés (Ordre du jour)

1. **Intégration de l'IA :** Fusionner l'intelligence artificielle dans la branche principale du projet.
2. **Développement de l'interface graphique (SDL) :** Mettre en place un plan de développement rapide pour terminer la fenêtre, l'affichage des tuiles et la gestion des actions du joueur.
3. **Architecture :** S'assurer de bien séparer le moteur de jeu de la partie visuelle (SDL).

---

## Discussions & Décisions

### 1. Finalisation et intégration de l'IA

- L'algorithme d'intelligence artificielle est maintenant optimisé et stable pour le mode multijoueur. Il est validé pour être officiellement intégré au reste du jeu. Plusieurs niveaux ont été implémentés après avoir étudié avec précision les différentes possibilités.

### 2. Urgence sur l'interface graphique (SDL)

- Il reste très peu de temps pour finaliser la version graphique.
- **Répartition du travail :** Jean-Charles va se concentrer sur la création de la fenêtre de jeu, la gestion des touches et de la souris (boucle d'événements) et le chargement des images. Marius et Samuel vont l'aider pour adapter l'affichage à l'écran et gérer la détection des clics de souris pour placer les pions.

### 3. Respect de l'architecture du code

- Nous avons une règle stricte : l'interface graphique ne doit servir qu'à afficher et à capter les actions du joueur. Toute la logique du jeu (vérifier si un coup est autorisé, compter les points) doit rester gérée par le moteur interne.

---

## Plan d'action (Tâches à faire)

| Action / Tâche                                                         | Échéance  |
| :--------------------------------------------------------------------- | :-------- |
| **Créer la fenêtre de jeu et charger les images des tuiles**           | 25 mai    |
| **Fusionner l'Intelligence Artificielle dans le projet principal**     | 25 mai    |
| **Gérer la détection des clics de souris pour le placement des pions** | 26 mai    |
| **Corriger les derniers bugs d'affichage visuel et de zoom**           | 27-28 mai |

---

**Prochaine réunion :** Bilan final du projet après le rendu.
