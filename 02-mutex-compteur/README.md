# 02 - Compteur partagé et mutex mal placé

## Objectif

Montrer qu'un mutex ne protège une donnée que si **tous** les threads utilisent le même.

## Fonctionnement

Quatre threads incrémentent 100 000 fois le même compteur. Chaque `Ouvrier` verrouille `m_mutexLocal`, un mutex qui n'appartient qu'à lui : aucun thread n'en bloque donc un autre.

## À observer

Le programme affiche la valeur obtenue, la valeur attendue (400 000) et les pertes. Le nombre de pertes varie d'un lancement à l'autre. Le code de retour vaut 1 s'il y a des pertes.

## Correction

Un seul mutex partagé, comme dans [06-raii-qmutexlocker](../06-raii-qmutexlocker).
