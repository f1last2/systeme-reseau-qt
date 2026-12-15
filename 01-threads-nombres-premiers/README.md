# 01 - Nombres premiers dans un thread

## Objectif

Compter les nombres premiers jusqu'à N sans figer la fenêtre.

## Fonctionnement

- `WorkerThread` fait le calcul dans `run()`, donc dans un nouveau thread.
- Le signal `progress` met à jour la barre, une fois tous les 1 % pour ne pas saturer la file d'événements.
- Le signal `resultReady` envoie le résultat à la fenêtre.
- Le bouton Stop appelle `requestInterruption()`, que la boucle de calcul vérifie à chaque tour.
- À la fermeture de la fenêtre, `wait()` attend la fin du thread.

## Fichiers

| Fichier | Rôle |
|---|---|
| `workerthread.h/.cpp` | Le thread de calcul |
| `mainwindow.h/.cpp/.ui` | La fenêtre |

## À observer

Le témoin en bas de la fenêtre continue de clignoter pendant le calcul : le thread graphique reste libre. Pour N = 1 000 000, le résultat est 78 498.
