# Vérification

Les huit programmes ont été compilés le 12 décembre 2026 pour arduino:avr:uno avec Arduino AVR Boards 1.8.8, Adafruit SSD1306 2.5.18, Adafruit GFX Library 2.0.0, Adafruit BusIO 1.17.4 et Rtc by Makuna 2.5.0. Wire et EEPROM proviennent du cœur AVR.

La première tentative dans l’environnement isolé a échoué au lancement d’avr-g++ avec « Illegal System DLL Relocation ». La compilation a ensuite réussi hors de cet environnement, avec les mêmes outils. Cet échec initial venait de l’environnement et ne constituait pas un diagnostic du programme.

| Programme | Compilation | Flash (octets) | SRAM statique (octets) |
|---|---|---:|---:|
| smart_alarm | Réussie | 21224 | 608 |
| 00_i2c_scanner | Réussie | 3784 | 480 |
| 01_oled_test | Réussie | 13688 | 374 |
| 02_rtc_test | Réussie | 5902 | 225 |
| 03_buzzer_test | Réussie | 930 | 9 |
| 04_buttons_test | Réussie | 13900 | 378 |
| 05_led_test | Réussie | 848 | 9 |
| 06_integration_test | Réussie | 19650 | 453 |

La bibliothèque SSD1306 installée alloue dynamiquement WIDTH * ((HEIGHT + 7) / 8), soit 1 024 octets pour cet écran. Le programme principal dispose donc d’environ 416 octets après les variables globales et le tampon d’écran, avant les frais d’allocation, les autres allocations et la pile. Ce calcul n’est pas une mesure de mémoire libre à l’exécution. La stabilité et la marge de pile nécessitent une vérification sur le matériel.

La compilation vérifie la compatibilité des fonctions de délai Wire et de display.begin utilisées. Aucun téléversement ni essai physique n’a été effectué. Le programme principal est identique octet par octet au dernier fichier fourni. Les noms des programmes et de leurs dossiers, ainsi que les liens Markdown relatifs, ont été vérifiés.

La traduction française n’a modifié aucun programme .ino. Les résultats ci-dessus restent ceux de la compilation initiale ; aucune nouvelle compilation n’a été nécessaire pour la traduction documentaire.

Pour reproduire avec les versions indiquées :
```sh
arduino-cli compile --fqbn arduino:avr:uno src/smart_alarm
arduino-cli compile --fqbn arduino:avr:uno tests/06_integration_test
```
