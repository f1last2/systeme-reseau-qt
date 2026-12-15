# 03 - Surveillance avec un verrou bloquant

## Objectif

Voir l'effet d'un verrou gardé trop longtemps.

## Fonctionnement

- `Sonde` écrit 12 fois la température et la pression. Elle garde le mutex 300 ms à chaque mesure.
- `Releveur` lit ces valeurs 50 fois avec `lock()`, qui attend que le mutex soit libre.

## À observer

Les relevés arrivent par paquets : le releveur reste bloqué pendant chaque mesure. Les deux valeurs lues sont toujours cohérentes entre elles, car elles sont copiées sous le même verrou.

## Pistes d'amélioration

- Faire la mesure lente hors du verrou, et ne verrouiller que l'écriture.
- Utiliser `tryLock()` pour faire autre chose quand le mutex est pris.
