# 04 - Station de lavage et pistolet de départ

## Objectif

Utiliser un sémaphore de deux façons : compter des places, puis donner un signal.

## Fonctionnement

**Étape 1, la station de lavage.** Huit clients se partagent trois places. `QSemaphore(3)` limite les entrées. Un mutex séparé protège les compteurs.

**Étape 2, le pistolet de départ.** Six coureurs attendent sur `QSemaphore(0)`. Un seul `release(6)` les libère tous.

## À observer

- `maxOccupants` ne dépasse jamais 3 et `finis` vaut 8.
- Aucun coureur ne part avant `PAF !`. L'ordre des départs peut changer.
