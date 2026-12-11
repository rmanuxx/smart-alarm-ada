# Intégration intermédiaire

## Objectif et provenance
Vérifier le fonctionnement de cette étape indépendamment du réveil complet. Code original extrait de la conversation fournie, et non récupéré depuis un ancien fichier sur disque.

## Composants et câblage
Uno, OLED, DS1302 et deux boutons. Suivre les lignes correspondantes du [guide de câblage](../../docs/wiring.md), alimentation débranchée.

## Bibliothèques
Adafruit SSD1306, Adafruit GFX Library, Adafruit BusIO, Wire, Rtc by Makuna.

## Explication, procédure et résultat attendu
Ouvrir le fichier .ino de ce dossier dans Arduino IDE, sélectionner Uno et le bon port, compiler puis téléverser. Vérifier la date, l’heure, la progression des secondes et les libellés des deux boutons. Le téléversement remplace le programme installé. Les éventuels délais bloquants du code historique sont conservés.

## Observations réelles
Aucune validation complète pour ce programme exact. Un fonctionnement général a été signalé plus tard, suivi du gel sur power bank.

## Problèmes et corrections
Cette étape historique exclut buzzer, EEPROM et interface par gestes. Utiliser le programme principal pour la validation complète.

## État final
Les confirmations historiques sont précisées ci-dessus. Aucun essai matériel nouveau n’a été effectué lors de l’organisation du dépôt. La compilation a réussi ; voir le [rapport de vérification](../../docs/verification.md).
