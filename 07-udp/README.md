# 07 - Échange UDP

## Objectif

Envoyer des datagrammes entre deux programmes et répondre à l'expéditeur.

## Fonctionnement

- `recepteur` écoute sur `127.0.0.1:9001` et répond `pong` à chaque datagramme.
- `emetteur` envoie les datagrammes, puis compte les réponses reçues.

## Lancer

Démarrer `recepteur`, puis `emetteur` dans un deuxième terminal.

| Variable (émetteur) | Rôle | Défaut |
|---|---|---|
| `COUNT` | Nombre de datagrammes | 1 |
| `SIZE` | Taille en octets (sinon le texte `ping N`) | 0 |
| `WAIT_MS` | Durée d'attente des réponses | 1000 |

```powershell
$env:COUNT = 5
.\build\emetteur.exe
```

## À observer

- Sans récepteur, les envois peuvent quand même être acceptés : UDP ne vérifie pas la présence du destinataire.
- Avec un grand `COUNT`, comparer les envois acceptés et les réponses reçues.
