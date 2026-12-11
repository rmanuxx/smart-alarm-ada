# Affichage OLED

## Objectif et provenance
Vérifier le fonctionnement de cette étape indépendamment du réveil complet. Code original extrait de la conversation fournie, et non récupéré depuis un ancien fichier sur disque.

## Composants et câblage
Uno et OLED. Suivre les lignes correspondantes du [guide de câblage](../../docs/wiring.md), alimentation débranchée.

## Bibliothèques
Adafruit SSD1306, Adafruit GFX Library, Adafruit BusIO, Wire.

## Explication, procédure et résultat attendu
Ouvrir le fichier .ino de ce dossier dans Arduino IDE, sélectionner Uno et le bon port, compiler puis téléverser. Le programme initialise l’écran à 0x3C et affiche un message de bienvenue. Vérifier que le texte apparaît. Le téléversement remplace le programme installé. Les éventuels délais bloquants du code historique sont conservés.

## Observations réelles
Affichage réussi signalé après installation de GFX.

## Problèmes et corrections
Adafruit_GFX.h était absent ; installation de la bibliothèque. Les défauts de masse ultérieurs sont décrits dans le dépannage.

## État final
Les confirmations historiques sont précisées ci-dessus. Aucun essai matériel nouveau n’a été effectué lors de l’organisation du dépôt. La compilation a réussi ; voir le [rapport de vérification](../../docs/verification.md).
