# 00 - Convertisseur Celsius vers Fahrenheit

## Objectif

Prendre en main Qt Widgets : une fenêtre, un bouton et une réaction au clic.

## Fonctionnement

1. On saisit une température en degrés Celsius.
2. Le clic sur **Convertir** déclenche une fonction lambda, reliée au signal `clicked` par `connect()`.
3. Le résultat `F = C × 9/5 + 32` s'affiche avec un chiffre après la virgule.

## À observer

- `25` donne `77.0`.
- Un texte qui n'est pas un nombre affiche `Saisie invalide.`

## Limite

Seuls les nombres entiers sont acceptés : `25.5` est refusé.
