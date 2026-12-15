# 08 - Client et serveur TCP

## Objectif

Échanger des messages sur TCP, qui transporte un flux d'octets et non des messages.

## Protocole

- Le client envoie des lignes terminées par `\n` : `ping 1`, `ping 2`…
- Le serveur répond `ack N` à chaque ligne complète.

## Fonctionnement

Une réception peut contenir plusieurs lignes, ou seulement une partie d'une ligne. Les octets vont donc dans un tampon, découpé à chaque `\n`. Le serveur garde un tampon par client.

## Lancer

Démarrer `serveur`, puis `client` dans un deuxième terminal.

| Variable | Programme | Rôle | Défaut |
|---|---|---|---|
| `COUNT` | client | Nombre de messages | 3 |
| `WAIT_MS` | client | Durée d'attente des réponses | 1000 |
| `EXIT_MS` | serveur | Arrêt automatique après ce délai | jamais |

## À observer

Avec Wireshark, sur l'interface de bouclage et le filtre `tcp.port == 9001`, on voit l'ouverture de la connexion, les échanges, puis la fermeture.
