# Fonctionnement et validation

Le programme principal est la dernière version complète fournie par l’utilisateur. Il est conservé sans modification, avec ses commentaires et textes d’écran français. Il n’est pas présenté comme une version dont la stabilité serait validée.

## Boutons et états
`gererBouton` applique un anti-rebond de 30 ms sur RESET, une attente de 350 ms pour l’appui simple et un seuil de 1 500 ms pour l’appui long. Un double appui passe de HORLOGE à HEURES, puis alterne HEURES et MINUTES. Un appui simple incrémente la valeur sélectionnée. Un appui long enregistre et quitte le réglage. STOP est lu directement, sans anti-rebond : il coupe le son et marque la minute correspondante comme traitée. Aucun délai d’inactivité ne ferme le menu.

## Alarme et sauvegarde
`gererAlarme` compare heures et minutes et garde la minute absolue déjà traitée en RAM. Le réglage empêche la sonnerie. Celle-ci alterne HIGH et LOW toutes les 500 ms et s’arrête après 60 secondes. `sauvegarderAlarme` écrit heures et minutes aux adresses EEPROM 0 et 1, puis le marqueur 0xA5 à l’adresse 2. Cette séquence n’est pas transactionnelle. Redémarrer pendant la minute de l’alarme peut relancer la sonnerie, car la minute déjà traitée n’est pas persistante.

## Horloge et affichage
Le RTC est démarré et réglé sur l’heure de compilation si sa date est invalide ou antérieure à celle-ci. Cette logique ne corrige pas une horloge en avance. `afficherEcran` dessine date, heure, alarme et état toutes les 150 ms hors récupération. `afficherDeuxChiffres` ajoute le zéro initial.

## Récupération et limites
`verifierOLED` réagit au drapeau de dépassement du délai Wire, suspend l’affichage et espace les tentatives d’au moins une seconde. Il interroge 0x3C avant réinitialisation. Les 25 000 microsecondes concernent chaque opération Wire, pas la durée totale de la boucle. Un échec d’allocation initiale arrête volontairement le programme avec la LED allumée. Une absence d’écran produisant seulement un NACK peut ne pas lever le drapeau de dépassement. La récupération précède STOP et peut retarder sa prise en compte. Aucun watchdog ni déblocage garanti d’un bus physiquement bloqué n’est implémenté. La LED indique l’activité de la boucle, pas la sonnerie.

## Procédure de validation matérielle — à effectuer
Consigner les versions, l’alimentation, la durée et les résultats réels. Vérifier le silence initial, la date et les secondes, les gestes RESET, les passages 23→0 et 59→0, la conservation EEPROM, une alarme une minute à l’avance, l’arrêt par STOP sans reprise dans la même minute, l’arrêt automatique à 60 secondes, l’absence de son en réglage et la conservation de l’heure sur pile. Observer au moins 24 heures sur USB puis sur le power bank prévu. Lors d’un gel, relever l’état de la LED et les messages série. Ne pas débrancher les fils sous tension pour provoquer une panne.

## Améliorations envisagées, non appliquées
Détecter les pertes signalées uniquement par NACK, limiter la durée de récupération, mesurer la marge SRAM, vérifier l’alimentation, rendre la sauvegarde EEPROM résistante aux coupures et définir une récupération matérielle du bus validée par des essais.
