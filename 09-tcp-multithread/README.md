# 09 - Serveur TCP multithread

## Objectif

Servir plusieurs clients en même temps, puis protéger les compteurs qu'ils partagent.

## Fonctionnement

- `ThreadedServer` redéfinit `incomingConnection()` et crée un thread par client.
- `ClientWorker` crée sa socket **dans** `run()`, donc dans son propre thread.
- Le tampon de chaque client est local. Seuls les compteurs globaux sont partagés.
- `LOCK=1` protège ces compteurs avec un mutex. Sans cette option, la course de données est volontaire.

## Protocole

Pour chaque ligne reçue, le serveur répond `ack N taille`.

## Lancer

Démarrer `serveur`, puis `client` dans un deuxième terminal.

| Variable | Programme | Rôle | Défaut |
|---|---|---|---|
| `PORT` | les deux | Port TCP | 9001 |
| `LOCK` | serveur | 1 = compteurs protégés | 0 |
| `SLOW_MS` | serveur | Traitement simulé par ligne | 0 |
| `EXIT_MS` | serveur | Arrêt et bilan après ce délai | jamais |
| `CLIENTS` | client | Connexions simultanées | 1 |
| `COUNT` | client | Messages par connexion | 2 |
| `SIZE` | client | Taille des messages en octets | texte `ping` |
| `WAIT_MS` | client | Durée d'écoute des réponses | 1000 |
| `CLOSE_ON_DONE` | client | 1 = fermer dès que tout est acquitté | 0 |

```powershell
# Terminal 1
$env:LOCK = 1; $env:EXIT_MS = 15000
.\build\serveur.exe

# Terminal 2
$env:CLIENTS = 8; $env:COUNT = 500; $env:CLOSE_ON_DONE = 1
.\build\client.exe
```

## À observer

8 clients × 500 messages = 4 000 lignes attendues dans le bilan du serveur. Comparer avec `LOCK=0` : des lignes peuvent manquer au compteur.

## Limites

- À l'arrêt, les threads encore actifs ne sont pas attendus.
- Le nombre de threads simultanés n'est pas limité ; un sémaphore pourrait le faire.

Le client de charge `client/main.cpp` a été fourni par l'enseignant.
