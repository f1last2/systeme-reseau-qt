# Système et réseau avec Qt 6

Exercices de programmation **concurrente** (threads, mutex, sémaphores) et **réseau** (UDP, TCP) en C++ avec Qt 6, précédés d'une courte prise en main de Qt.

Réalisés en L3 Informatique, parcours Produits et Services Multimédia, à l'Université Marie et Louis Pasteur (Montbéliard), en 2026.

## Sommaire

- [Contenu du dépôt](#contenu-du-dépôt)
- [Prérequis](#prérequis)
- [Compiler et lancer](#compiler-et-lancer)
- [Notions travaillées](#notions-travaillées)
- [Limites connues](#limites-connues)
- [Auteur](#auteur)

## Contenu du dépôt

Les dossiers sont numérotés dans l'ordre de progression. Chacun est un projet CMake indépendant, avec son propre README.

### Prise en main de Qt

| Dossier | Sujet | Classes Qt |
|---|---|---|
| [00-convertisseur](00-convertisseur) | Convertir des degrés Celsius en Fahrenheit | `QMainWindow`, signaux et slots |

### Threads et synchronisation

| Dossier | Sujet | Classes Qt |
|---|---|---|
| [01-threads-nombres-premiers](01-threads-nombres-premiers) | Compter les nombres premiers sans bloquer la fenêtre | `QThread`, signaux et slots |
| [02-mutex-compteur](02-mutex-compteur) | Pourquoi un mutex par thread ne protège rien | `QMutex` |
| [03-mutex-surveillance](03-mutex-surveillance) | Un verrou gardé trop longtemps ralentit les autres threads | `QMutex` |
| [04-semaphore-lavage](04-semaphore-lavage) | Limiter l'accès à 3 places, puis donner un départ commun | `QSemaphore` |
| [05-semaphore-dormeur](05-semaphore-dormeur) | Un thread endormi ne voit pas le drapeau d'arrêt | `QSemaphore`, `std::atomic` |
| [06-raii-qmutexlocker](06-raii-qmutexlocker) | Libérer le verrou automatiquement, même après un `return` | `QMutexLocker` |

### Réseau

| Dossier | Sujet | Classes Qt |
|---|---|---|
| [07-udp](07-udp) | Envoyer des datagrammes et répondre à l'expéditeur | `QUdpSocket` |
| [08-tcp](08-tcp) | Découper un flux TCP en lignes et les acquitter | `QTcpServer`, `QTcpSocket` |
| [09-tcp-multithread](09-tcp-multithread) | Servir chaque client dans son propre thread | `QTcpServer`, `QThread`, `QMutex` |

## Prérequis

- Qt 6.5 ou plus récent (modules Core, Widgets et Network)
- CMake 3.21 ou plus récent
- Un compilateur C++17 (MinGW 64 bits sous Windows, par exemple)

## Compiler et lancer

### Avec Qt Creator

1. *Fichier > Ouvrir un fichier ou projet*
2. Choisir le `CMakeLists.txt` du dossier voulu
3. Sélectionner un kit Qt 6, puis lancer avec `Ctrl+R`

### En ligne de commande

Depuis la racine du dépôt, en adaptant le chemin de Qt :

```powershell
cd 04-semaphore-lavage
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_PREFIX_PATH="C:/Qt/6.11.2/mingw_64"
cmake --build build
.\build\ex3_semaphore.exe
```

`cmake`, `mingw32-make` et le dossier `bin` de Qt doivent être dans le `PATH`.

## Notions travaillées

| Notion | À retenir | Exercices |
|---|---|---|
| Thread de travail | Un long calcul quitte le thread graphique et communique par signaux | 01 |
| Course de données | Lire, modifier puis écrire une variable partagée n'est pas atomique | 02, 09 |
| Mutex | Tous les threads doivent verrouiller **le même** mutex, le moins longtemps possible | 02, 03, 06 |
| Sémaphore | Il compte des places disponibles ou sert de signal de départ | 04, 05 |
| RAII | Le destructeur de `QMutexLocker` libère le verrou dans tous les cas | 06, 09 |
| UDP | Un envoi correspond à un datagramme, sans garantie d'arrivée | 07 |
| TCP | C'est un flux d'octets : il faut un tampon et un séparateur | 08, 09 |

## Limites connues

- **01** : après un clic sur Stop, la fenêtre affiche le compte partiel sous la forme `π(N) = …`, comme si le calcul était complet.
- **02, 03 et 05** : ce sont des contre-exemples volontaires. Ils montrent un problème, pas la bonne solution.
- **09** : à l'arrêt par `EXIT_MS`, le serveur n'attend pas la fin des clients encore connectés, et le nombre de threads n'est pas limité.

## Auteur

Siruise AKODJINLOSSI, étudiant en L3 Informatique PSM.

Les sujets et certains fichiers de départ, dont le client de charge de l'exercice 09, ont été fournis par l'enseignant.
