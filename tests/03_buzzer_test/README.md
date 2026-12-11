# Polarité du buzzer

## Objectif et provenance
Vérifier le fonctionnement de cette étape indépendamment du réveil complet. Code original extrait de la conversation fournie, et non récupéré depuis un ancien fichier sur disque.

## Composants et câblage
Uno et module buzzer actif à trois broches. Suivre les lignes correspondantes du [guide de câblage](../../docs/wiring.md), alimentation débranchée.

## Bibliothèques
Aucune bibliothèque supplémentaire.

## Explication, procédure et résultat attendu
Ouvrir le fichier .ino de ce dossier dans Arduino IDE, sélectionner Uno et le bon port, compiler puis téléverser. Le programme applique HIGH pendant trois secondes puis LOW pendant trois secondes. Attendre le son pendant HIGH et le silence pendant LOW. Le téléversement remplace le programme installé. Les éventuels délais bloquants du code historique sont conservés.

## Observations réelles
L’utilisateur a explicitement confirmé le son pendant le premier intervalle HIGH.

## Problèmes et corrections
L’hypothèse active LOW a été corrigée. Les trois secondes appartiennent au test, pas à la durée finale de l’alarme.

## État final
Les confirmations historiques sont précisées ci-dessus. Aucun essai matériel nouveau n’a été effectué lors de l’organisation du dépôt. La compilation a réussi ; voir le [rapport de vérification](../../docs/verification.md).
