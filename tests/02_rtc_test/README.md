# Horloge DS1302

## Objectif et provenance
Vérifier le fonctionnement de cette étape indépendamment du réveil complet. Code original extrait de la conversation fournie, et non récupéré depuis un ancien fichier sur disque.

## Composants et câblage
Uno et DS1302. Suivre les lignes correspondantes du [guide de câblage](../../docs/wiring.md), alimentation débranchée.

## Bibliothèques
Rtc by Makuna, qui fournit ThreeWire.

## Explication, procédure et résultat attendu
Ouvrir le fichier .ino de ce dossier dans Arduino IDE, sélectionner Uno et le bon port, compiler puis téléverser. Lire le moniteur série à 9600 bauds et vérifier la progression des secondes. Le téléversement remplace le programme installé. Les éventuels délais bloquants du code historique sont conservés.

## Observations réelles
Aucun résultat isolé pour ce programme exact ; le fonctionnement intégré a été signalé plus tard.

## Problèmes et corrections
Ce test historique règle l’heure de compilation à CHAQUE redémarrage. Réinstaller le programme principal après les essais.

## État final
Les confirmations historiques sont précisées ci-dessus. Aucun essai matériel nouveau n’a été effectué lors de l’organisation du dépôt. La compilation a réussi ; voir le [rapport de vérification](../../docs/verification.md).
