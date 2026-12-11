# LED de diagnostic

## Objectif et provenance
Vérifier le fonctionnement de cette étape indépendamment du réveil complet. Test autonome reconstitué à partir des fragments historiques de diagnostic LED.

## Composants et câblage
Uno et sa LED intégrée. Suivre les lignes correspondantes du [guide de câblage](../../docs/wiring.md), alimentation débranchée.

## Bibliothèques
Aucune bibliothèque supplémentaire.

## Explication, procédure et résultat attendu
Ouvrir le fichier .ino de ce dossier dans Arduino IDE, sélectionner Uno et le bon port, compiler puis téléverser. La LED L change d’état toutes les 500 ms grâce à millis(), sans delay(). Observer plusieurs cycles. Le téléversement remplace le programme installé. Les éventuels délais bloquants du code historique sont conservés.

## Observations réelles
Aucun résultat physique fourni pour ce test de diagnostic.

## Problèmes et corrections
Programme autonome reconstitué à partir des instructions historiques de setup et loop. La LED ne prouve pas la justesse du RTC.

## État final
Les confirmations historiques sont précisées ci-dessus. Aucun essai matériel nouveau n’a été effectué lors de l’organisation du dépôt. La compilation a réussi ; voir le [rapport de vérification](../../docs/verification.md).
