# Journal rétrospectif du développement

Les étapes suivent l’ordre de la conversation fournie, sans dates de publication inventées. Les affirmations des anciennes réponses de l’assistant ne constituent pas à elles seules des preuves de validation.

1. Préparation d’un réveil sur breadboard avec écran, horloge et buzzer. Les premières hypothèses DS1307/DS3231 ont été remplacées par le DS1302 après identification des broches.
2. Détection I2C et affichage d’un message. L’utilisateur a confirmé la détection puis l’affichage après installation de la bibliothèque GFX manquante.
3. Connexion du DS1302 sur D5/D6/D7, lecture série de l’heure, puis affichage de la date et de l’heure sur OLED.
4. Ajout des boutons STOP et RESET et recherche d’un défaut de masse. L’utilisateur a signalé avoir corrigé un mauvais branchement GND.
5. Test indépendant des libellés des boutons : fonctionnement confirmé. Une seconde masse mobile a provoqué une extinction intermittente de l’écran ; sa correction a été signalée.
6. Réglage des heures et minutes avec appuis simples, doubles et longs, anti-rebond et sauvegarde EEPROM.
7. Retard de sept minutes signalé. Proposition de mise à l’heure à partir de la compilation pour corriger une heure valide mais ancienne ; aucune mesure du décalage final disponible.
8. Recherche de la cause d’une sonnerie accompagnée d’un écran noir. Passage du buzzer à deux broches au module à trois broches. L’utilisateur a confirmé le son pendant les trois secondes à HIGH, corrigeant l’hypothèse active LOW.
9. Intégration de l’alarme quotidienne, de STOP, de l’alternance de 500 ms et de l’arrêt à 60 secondes. L’utilisateur a indiqué que tout fonctionnait, sans compte rendu détaillé de tous les critères.
10. Signalement ultérieur d’un gel de l’heure sur power bank, avec retour à l’heure actuelle après redémarrage. La fermeture du moniteur série était une hypothèse, pas une cause démontrée. Alimentation, contacts et blocage I2C restaient à examiner.
11. Ajout de fragments de diagnostic par LED, puis proposition d’un délai maximal I2C et d’une récupération OLED. Aucun résultat physique après cette modification n’était consigné.
12. Le dernier programme complet fourni contient le délai I2C avant initialisation OLED, begin à quatre paramètres, l’espacement des tentatives, la LED et l’affichage direct à deux chiffres. Il est conservé à l’identique dans src. Sa stabilité prolongée reste à valider.

## Provenance
Sources : conversation collée par l’utilisateur, consignes d’organisation du dépôt et programme complet fourni ensuite. Le partage Web était inaccessible. Les tests ont été extraits de la conversation ; le programme autonome de LED est explicitement reconstitué. Un programme Wokwi local utilisant un DS1307 a été exclu. Aucun dépôt Git historique n’a été retrouvé ou modifié. Les chemins locaux privés ne sont pas reproduits ici.
