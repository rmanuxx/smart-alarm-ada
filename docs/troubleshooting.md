# Dépannage

## Bibliothèque GFX absente

**Problème et symptômes :** Compilation impossible : Adafruit_GFX.h introuvable.

**Causes possibles :** Bibliothèque manquante.

**Diagnostic :** Vérifier le gestionnaire de bibliothèques puis compiler le test OLED.

**Tentatives de correction :** Installation de GFX et de ses dépendances.

**Confirmation disponible :** L’utilisateur a ensuite confirmé l’affichage.

**État final :** Résolu dans l’historique.

**Enseignement :** Installer les dépendances avant de rechercher une panne de câblage.

## Écran noir et mauvais contacts de masse

**Problème et symptômes :** Extinction de l’écran ; GND incorrect ou mobile signalé.

**Causes possibles :** Masse commune intermittente.

**Diagnostic :** Couper l’alimentation, vérifier la continuité et fixer les connexions.

**Tentatives de correction :** Correction du GND à deux reprises.

**Confirmation disponible :** L’utilisateur a identifié les défauts de masse.

**État final :** Ces défauts sont confirmés ; le gel ultérieur reste un problème distinct.

**Enseignement :** Une modification logicielle ne répare pas un fil instable.

## Retard de sept minutes

**Problème et symptômes :** Heure affichée avec sept minutes de retard.

**Causes possibles :** Une heure valide mais ancienne échappait au contrôle de validité seul.

**Diagnostic :** Comparer au PC de compilation et examiner l’initialisation.

**Tentatives de correction :** Régler sur l’heure de compilation si invalide ou antérieure à celle-ci.

**Confirmation disponible :** Aucune mesure du décalage après correction fournie.

**État final :** Modification présente ; précision non vérifiée.

**Enseignement :** L’heure de compilation inclut le retard de compilation et de transfert, sans synchronisation réseau.

## Polarité du buzzer et écran noir

**Problème et symptômes :** Sonnerie alors que l’écran restait noir.

**Causes possibles :** Polarité supposée incorrecte, charge sur l’alimentation ou contacts.

**Diagnostic :** Isoler le buzzer et exécuter le test HIGH/LOW.

**Tentatives de correction :** Passage au module à trois broches et correction des constantes.

**Confirmation disponible :** L’utilisateur a confirmé que HIGH déclenche le son.

**État final :** Polarité résolue ; cause électrique de l’écran noir non isolée avec certitude.

**Enseignement :** Les trois secondes concernent le test de polarité, pas la durée finale de l’alarme.

## Gel sur power bank

**Problème et symptômes :** L’heure cesse d’avancer ; le redémarrage rétablit l’heure actuelle.

**Causes possibles :** Blocage I2C, alimentation, contacts ou autre arrêt du programme ; rôle du port série non confirmé.

**Diagnostic :** Observer la LED L, comparer à une alimentation USB stable et consulter les messages de récupération.

**Tentatives de correction :** LED d’activité, délai Wire de 25 ms et récupération OLED avec une seconde entre tentatives.

**Confirmation disponible :** Aucun résultat prolongé fourni après le dernier correctif.

**État final :** Non résolu par une preuve matérielle.

**Enseignement :** Le retour à l’heure actuelle suggère que le RTC continue de compter, sans le démontrer à lui seul.
