# Boutons et écran

## Objectif et provenance
Vérifier le fonctionnement de cette étape indépendamment du réveil complet. Code original extrait de la conversation fournie, et non récupéré depuis un ancien fichier sur disque.

## Composants et câblage
Uno, deux boutons et OLED. Suivre les lignes correspondantes du [guide de câblage](../../docs/wiring.md), alimentation débranchée.

## Bibliothèques
Adafruit SSD1306, Adafruit GFX Library, Adafruit BusIO, Wire.

## Explication, procédure et résultat attendu
Ouvrir le fichier .ino de ce dossier dans Arduino IDE, sélectionner Uno et le bon port, compiler puis téléverser. Le programme affiche ATTENTE, STOP, RESET ou STOP+RESET. Essayer chaque bouton, puis les deux ensemble. Le téléversement remplace le programme installé. Les éventuels délais bloquants du code historique sont conservés.

## Observations réelles
L’utilisateur a confirmé le fonctionnement des boutons à l’écran.

## Problèmes et corrections
INPUT_PULLUP donne LOW pendant un appui. Ce test ne gère ni anti-rebond ni gestes ; STOP+RESET peut être tronqué avec la taille de texte 2.

## État final
Les confirmations historiques sont précisées ci-dessus. Aucun essai matériel nouveau n’a été effectué lors de l’organisation du dépôt. La compilation a réussi ; voir le [rapport de vérification](../../docs/verification.md).
