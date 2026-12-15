# 05 - Le dormeur qui ne voit pas le drapeau

## Objectif

Montrer qu'un drapeau d'arrêt ne suffit pas quand le thread est bloqué.

## Fonctionnement

1. `Dormeur` s'endort dans `acquire()` sur un sémaphore vide.
2. Le programme principal lève le drapeau atomique `arrete`.
3. Le dormeur ne réagit pas : il ne peut pas relire le drapeau tant qu'il dort.
4. Après 1 seconde, `release()` le réveille. Il relit alors le drapeau et s'arrête.

## À observer

Le programme affiche un `ECHEC` et renvoie le code 1. **C'est le résultat attendu** de la démonstration.

## À retenir

Pour arrêter un thread bloqué, il faut lever le drapeau **et** le réveiller.
