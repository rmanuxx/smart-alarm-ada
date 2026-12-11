# Réveil Arduino Smart Alarm

Un réveil réalisé progressivement sur breadboard avec un Arduino Uno, une horloge DS1302, un écran OLED I2C et un buzzer actif. Ce dépôt retrace les tests de composants, la création de l’interface et les recherches de panne du projet.

**État du projet :** dernière version fournie conservée à l’identique. Les huit programmes ont compilé pour Uno. La stabilité prolongée après ajout de la récupération OLED reste à confirmer sur le montage.

## Objectifs et fonctionnalités
Afficher la date et l’heure, régler une alarme quotidienne avec deux boutons et conserver son réglage dans l’EEPROM. La pile du RTC permet de conserver l’heure. Le programme comporte une LED de diagnostic et une tentative de récupération après expiration du délai I2C. La sonnerie alterne 500 ms de son et 500 ms de silence, avec un arrêt automatique après 60 secondes.

## Matériel et logiciels
Voir la [liste des composants](docs/components.md) et le [guide de câblage](docs/wiring.md). Le montage utilise un Uno, un OLED 128 × 64 à l’adresse 0x3C, un DS1302 et un buzzer actif à trois broches commandé par HIGH.

Installer Arduino IDE, Arduino AVR Boards et les bibliothèques Adafruit SSD1306, Adafruit GFX Library, Adafruit BusIO et Rtc by Makuna. Wire et EEPROM sont fournies avec le cœur AVR. Wire doit proposer setWireTimeout, getWireTimeoutFlag et clearWireTimeoutFlag ; SSD1306 doit accepter les quatre paramètres de begin. Les versions réellement compilées figurent dans le [rapport de vérification](docs/verification.md).

| Connexion | Arduino Uno |
|---|---|
| OLED SDA / SCL / VDD / GND | A4 / A5 / 3,3 V / GND |
| RTC CLK / DAT / RST / VCC / GND | D5 / D6 / D7 / 5 V / GND |
| Boutons STOP / RESET | D2 / D3, chacun relié à GND lors de l’appui |
| Buzzer S / VCC / GND | D8 / 5 V / GND |
| LED de diagnostic | LED_BUILTIN |

## Architecture
```mermaid
flowchart LR
  RTC[Horloge DS1302] -->|ThreeWire| UNO[Arduino Uno]
  Boutons[STOP et RESET] --> UNO
  UNO -->|I2C| OLED[Écran SSD1306]
  UNO --> Buzzer[Buzzer actif HIGH]
  UNO <--> EEPROM[Réglage de l’alarme]
  UNO --> LED[Activité de la boucle]
```

```mermaid
stateDiagram-v2
  [*] --> Horloge
  Horloge --> Heures: double appui RESET
  Heures --> Minutes: double appui RESET
  Minutes --> Heures: double appui RESET
  Heures --> Horloge: appui long / sauvegarde
  Minutes --> Horloge: appui long / sauvegarde
  Horloge --> Sonnerie: minute correspondante non traitée
  Sonnerie --> Horloge: STOP ou 60 secondes
  Sonnerie --> Heures: double appui RESET / silence
```

Un appui simple sur RESET incrémente la valeur sélectionnée. Un appui long dure au moins 1,5 seconde. STOP coupe la sonnerie. Le bouton RESET du montage est une entrée de l’interface, distincte du bouton de réinitialisation physique de la carte. Voir le [fonctionnement détaillé](docs/implementation.md).

## Installation et utilisation
1. Couper l’alimentation, câbler les composants et vérifier leur compatibilité électrique.
2. Installer les dépendances, puis sélectionner Arduino Uno et le port de la carte.
3. Ouvrir src/smart_alarm/smart_alarm.ino, compiler et téléverser. Vérifier la date et l’heure de l’ordinateur avant compilation.
4. Faire un double appui sur RESET pour régler les heures, puis des appuis simples pour incrémenter. Faire un double appui pour passer aux minutes et maintenir RESET pour enregistrer et revenir à l’horloge.
5. Programmer l’alarme une minute à l’avance et suivre la [procédure de validation](docs/implementation.md). Le moniteur série à 9600 bauds permet de lire les messages de diagnostic.

## Tests des composants
- [Scanner I2C](tests/00_i2c_scanner)
- [Affichage OLED](tests/01_oled_test)
- [Horloge DS1302](tests/02_rtc_test)
- [Polarité du buzzer](tests/03_buzzer_test)
- [Boutons et OLED](tests/04_buttons_test)
- [LED de diagnostic](tests/05_led_test)
- [Intégration intermédiaire](tests/06_integration_test)

Chaque téléversement remplace le programme présent sur la carte. Les tests historiques conservent leur comportement d’origine : celui du RTC remet l’heure de compilation à chaque démarrage. Le test LED autonome est reconstitué. La validation de l’ensemble du réveil utilise le programme principal.

## Développement et difficultés rencontrées
Le [journal rétrospectif](docs/development-log.md) retrace l’identification du matériel, les essais, l’interface, l’EEPROM et le diagnostic. Le [guide de dépannage](docs/troubleshooting.md) distingue les mauvais contacts de masse et la polarité HIGH confirmés des résultats encore non vérifiés pour la synchronisation et le blocage. Le [journal des modifications](CHANGELOG.md) ne présente aucune publication historique fictive.

## Organisation du dépôt
```text
arduino-smart-alarm/
  tests/00_i2c_scanner/ ... 06_integration_test/  (.ino et README par dossier)
  src/smart_alarm/smart_alarm.ino
  docs/  câblage, composants, dépannage, historique,
         fonctionnement, vérification, licence et inventaire
  media/photos/.gitkeep
  media/videos/.gitkeep
  README.md
  CHANGELOG.md
  LICENSE
  .gitignore
```
L’[inventaire complet](docs/repository-report.md) décrit chaque fichier et les étapes de publication.

## Démonstration
Aucune photo ni vidéo n’a été fournie sous forme de fichier. Les dossiers media sont réservés aux futures démonstrations ; ils ne contiennent aucune démonstration simulée.

## Limites et améliorations possibles
Le blocage sur power bank n’a pas de résolution confirmée par un essai prolongé. L’alimentation et la compatibilité électrique exacte de l’OLED restent à vérifier. La récupération traite les délais I2C dépassés, sans couvrir toutes les pannes d’écran. La minute déjà traitée n’est pas conservée après redémarrage. Il n’y a ni snooze, ni commande de désactivation de l’alarme, ni watchdog, ni sortie automatique du réglage après inactivité. Les [améliorations envisagées](docs/implementation.md) n’ont pas été appliquées au programme fourni.

## Licence
[Licence MIT](LICENSE), choisie par le propriétaire. Son texte officiel est conservé en anglais. Les bibliothèques tierces gardent leurs licences respectives ; voir les [précisions](docs/license-status.md).
