# 06 - Verrou automatique avec QMutexLocker

## Objectif

Corriger le compteur de l'exercice 02 et ne plus jamais oublier un `unlock()`.

## Fonctionnement

`QMutexLocker` verrouille à sa création et déverrouille à sa destruction, à la fin du bloc.

1. **Compteur** : quatre threads partagent un seul mutex, sans aucune perte.
2. **Sortie anticipée** : `incrementerSiDessous()` peut faire un `return` en plein milieu. Un autre thread vérifie ensuite que le mutex est resté libre.
3. **Section critique** : le bloc `{ … }` la garde aussi courte que possible.

## À observer

- Étape 1 : `obtenu = 400000`, `pertes = 0`
- Étape 2 : `true` pour le plafond 10, `false` pour le plafond 3, `compteur = 6`
