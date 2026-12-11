# Câblage

| Broche du composant | Connexion Arduino Uno |
|---|---|
| OLED SDA | A4 |
| OLED SCK/SCL | A5 |
| OLED VDD | 3,3 V |
| OLED GND | GND |
| DS1302 CLK | D5 |
| DS1302 DAT | D6 |
| DS1302 RST/CE | D7 |
| DS1302 VCC / GND | 5 V / GND |
| Bouton STOP | D2 vers GND |
| Bouton RESET de l’interface | D3 vers GND |
| Buzzer actif S / + / − | D8 / 5 V / GND |
| LED de diagnostic | LED_BUILTIN, soit D13 sur Uno |

Les boutons utilisent INPUT_PULLUP : LOW signifie appuyé. RESET désigne ici le bouton de l’interface et non celui qui redémarre physiquement la carte. ThreeWire reçoit les arguments dans l’ordre DAT, CLK, RST : (6, 5, 7). Le DS1302 ne partage pas le bus I2C de l’OLED.

Débrancher l’alimentation avant toute modification. Séparer les rails 3,3 V et 5 V, avec une masse commune. Vérifier les éventuelles coupures au milieu des rails de la breadboard et fixer les fils GND. Employer le module buzzer à trois broches confirmé actif HIGH. Le remplacement par un buzzer nu nécessite de vérifier le courant et le circuit de commande.

L’OLED a fonctionné sous 3,3 V, mais la tolérance exacte du module et la compatibilité des niveaux I2C n’ont pas été établies à partir des photos. Un affichage fonctionnel ne prouve pas la tolérance au 5 V. Vérifier les spécifications et prévoir une adaptation des niveaux si nécessaire. Choisir la pile du RTC selon le module et son éventuel circuit de charge ; le programme n’active aucune configuration de charge de la pile.
