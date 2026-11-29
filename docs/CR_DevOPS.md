# Compte-rendu de Réunion : Stratégie DevOps et IA

**Date & Heure :** 15/05/2026 | 13h00 - 13h30  
**Présents :** Samuel, Roman, Jean-Charles, Marius

## Contexte & Ordre du jour

Le projet progresse à un rythme soutenu : les règles de jeu et le calcul des scores sont maintenant fonctionnels. L'IA de base (niveaux facile et intermédiaire) a été créée par Roman. Nous entrons dans une phase complexe où il faut d'une part intégrer une IA beaucoup plus intelligente (Max-N) pour le jeu multijoueur, et d'autre part s'assurer que notre code reste propre et sans bugs grâce à une bonne organisation de notre dépôt partagé (DevOps).

### Sujets abordés (Ordre du jour)

1. **Qualité et organisation du code (DevOps) :** Définir des règles d'équipe pour s'assurer que le code est toujours relu avant d'être partagé.
2. **Avancement de l'IA :** Point sur les premiers niveaux d'IA créés et sur les pistes pour développer une IA plus intelligente et performante.

---

## Discussions & Décisions

### 1. Organisation de groupe (DevOps) et validation du code

- **Fusions contrôlées :** Pour éviter d'introduire des erreurs dans la version de démonstration du jeu, on ne va jamais fusionner de nouvelles modifications directement sur les branches principales (`dev` et `main`) sans qu'elles aient été relues et validées par un autre membre du groupe (principe de relecture croisée).

### 2. Développement de l'Intelligence Artificielle

- **État de l'existant :** Les IA de niveaux facile et intermédiaire (qui jouent de façon simple et directe) sont prêtes.
- **IA intelligente (Max-N) :** Roman travaille principalement sur une IA plus avancée capable d'analyser plusieurs scénarios et d'anticiper les coups des autres joueurs.
- **Défi technique :** Pour réfléchir, l'IA doit copier virtuellement la partie en cours afin de tester ses coups. Nous devons veiller à ce que ces copies répétées ne ralentissent pas le jeu.

---

## Plan d'action (Tâches à faire)

| Action / Tâche                                                                       | Échéance       |
| :----------------------------------------------------------------------------------- | :------------- |
| **Respecter les relectures obligatoires avant d'ajouter de nouvelles modifications** | Jusqu'à la fin |
| **Améliorer et optimiser l'intelligence artificielle avancée (Max-N)**               | 24 mai         |

---

**Prochaine réunion :** Dans une semaine pour s'attaquer au défi graphique final.
