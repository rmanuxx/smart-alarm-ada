#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <ThreeWire.h>
#include <RtcDS1302.h>
#include <EEPROM.h>

// =====================================
// CONFIGURATION DES BROCHES
// =====================================

#define STOP 2
#define RESET 3
#define BUZZER 8

#define BUZZER_ON HIGH
#define BUZZER_OFF LOW

#define OLED_ADDRESS 0x3C
#define I2C_TIMEOUT 25000UL
#define REFRESH_INTERVAL 150UL

Adafruit_SSD1306 display(128, 64, &Wire, -1);

ThreeWire myWire(6, 5, 7);
RtcDS1302<ThreeWire> Rtc(myWire);

// =====================================
// VARIABLES
// =====================================

enum Mode {
  HORLOGE,
  HEURES,
  MINUTES
};

Mode mode = HORLOGE;

int alarmHour = 6;
int alarmMinute = 30;

bool sonnerie = false;
bool oledRecovery = false;

uint32_t derniereAlarme = 0xFFFFFFFFUL;

unsigned long debutSonnerie = 0;
unsigned long dernierAffichage = 0;
unsigned long derniereRecuperation = 0;

// Gestion du bouton RESET

bool ancienneLecture = HIGH;
bool etatStable = HIGH;
bool appuiLongDetecte = false;

unsigned long debutAppui = 0;
unsigned long dernierAppui = 0;
unsigned long dernierRebond = 0;

int clics = 0;

// =====================================
// INITIALISATION
// =====================================

void setup() {

  Serial.begin(9600);

  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(STOP, INPUT_PULLUP);
  pinMode(RESET, INPUT_PULLUP);

  digitalWrite(BUZZER, BUZZER_OFF);
  pinMode(BUZZER, OUTPUT);

  // Initialisation I2C
  Wire.begin();

  Wire.setWireTimeout(I2C_TIMEOUT, true);
  Wire.clearWireTimeoutFlag();

  // Initialisation OLED
  if (!display.begin(
      SSD1306_SWITCHCAPVCC,
      OLED_ADDRESS,
      true,
      false)) {

    Serial.println(F("ERREUR MEMOIRE OLED"));

    while (true) {
      digitalWrite(LED_BUILTIN, HIGH);
    }
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextWrap(false);
  display.display();

  // Initialisation RTC
  Rtc.Begin();
  Rtc.SetIsWriteProtected(false);
  Rtc.SetIsRunning(true);

  // Synchronisation RTC
  RtcDateTime compilation(__DATE__, __TIME__);
  RtcDateTime actuelle = Rtc.GetDateTime();

  if (!Rtc.IsDateTimeValid() ||
      !actuelle.IsValid() ||
      actuelle < compilation) {

    Rtc.SetDateTime(compilation);

    Serial.println(F("RTC SYNCHRONISE"));
  }

  // Recuperation de l'alarme
  if (EEPROM.read(2) == 0xA5 &&
      EEPROM.read(0) < 24 &&
      EEPROM.read(1) < 60) {

    alarmHour = EEPROM.read(0);
    alarmMinute = EEPROM.read(1);
  }

  Serial.println(F("SYSTEME PRET"));
}

// =====================================
// BOUCLE PRINCIPALE
// =====================================

void loop() {

  // LED de diagnostic
  digitalWrite(
    LED_BUILTIN,
    (millis() / 500) % 2
  );

  // Verification et recuperation OLED
  verifierOLED();

  // Gestion du bouton RESET
  gererBouton();

  // Arret prioritaire du buzzer
  if (digitalRead(STOP) == LOW) {
    arreterAlarme();
  }

  // Lecture RTC
  RtcDateTime now = Rtc.GetDateTime();

  // Verification RTC
  if (!now.IsValid() ||
      now.Hour() > 23 ||
      now.Minute() > 59 ||
      now.Second() > 59) {

    arreterAlarme();

    if (!oledRecovery &&
        millis() - dernierAffichage >= REFRESH_INTERVAL) {

      dernierAffichage = millis();

      display.clearDisplay();
      display.setTextSize(1);
      display.setCursor(20, 25);
      display.print(F("ERREUR RTC"));
      display.display();
    }

    return;
  }

  // Gestion de l'alarme
  gererAlarme(now);

  // Actualisation OLED
  if (!oledRecovery &&
      millis() - dernierAffichage >= REFRESH_INTERVAL) {

    dernierAffichage = millis();

    afficherEcran(now);
  }
}

// =====================================
// RECUPERATION AUTOMATIQUE OLED
// =====================================

void verifierOLED() {

  if (Wire.getWireTimeoutFlag()) {

    Wire.clearWireTimeoutFlag();

    oledRecovery = true;
  }

  if (!oledRecovery) {
    return;
  }

  // Attendre 1 seconde entre les tentatives
  if (millis() - derniereRecuperation < 1000UL) {
    return;
  }

  derniereRecuperation = millis();

  Serial.println(F("RECUPERATION OLED"));

  // Reinitialisation I2C
  Wire.begin();

  Wire.setWireTimeout(I2C_TIMEOUT, true);
  Wire.clearWireTimeoutFlag();

  // Verification de la communication
  Wire.beginTransmission(OLED_ADDRESS);

  if (Wire.endTransmission() != 0) {
    return;
  }

  // Reinitialisation OLED
  bool resultat = display.begin(
    SSD1306_SWITCHCAPVCC,
    OLED_ADDRESS,
    true,
    false
  );

  if (!resultat || Wire.getWireTimeoutFlag()) {
    return;
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextWrap(false);

  oledRecovery = false;

  Serial.println(F("OLED RECUPERE"));
}

// =====================================
// GESTION DU BOUTON RESET
// =====================================

void gererBouton() {

  unsigned long t = millis();

  bool lecture = digitalRead(RESET);

  // Anti-rebond
  if (lecture != ancienneLecture) {
    dernierRebond = t;
  }

  ancienneLecture = lecture;

  if (t - dernierRebond >= 30 &&
      lecture != etatStable) {

    etatStable = lecture;

    if (etatStable == LOW) {

      if (clics == 1 &&
          t - dernierAppui >= 350) {

        appuiSimple();
        clics = 0;
      }

      debutAppui = t;
      appuiLongDetecte = false;
    }

    else if (!appuiLongDetecte) {

      clics++;
      dernierAppui = t;

      if (clics == 2) {

        doubleAppui();
        clics = 0;
      }
    }
  }

  // Appui long
  if (etatStable == LOW &&
      !appuiLongDetecte &&
      t - debutAppui >= 1500) {

    appuiLongDetecte = true;
    clics = 0;

    if (mode != HORLOGE) {

      sauvegarderAlarme();
      mode = HORLOGE;
    }
  }

  // Appui simple
  if (etatStable == HIGH &&
      clics == 1 &&
      t - dernierAppui >= 350) {

    appuiSimple();
    clics = 0;
  }
}

// =====================================
// APPUI SIMPLE
// =====================================

void appuiSimple() {

  if (mode == HEURES) {

    alarmHour = (alarmHour + 1) % 24;
  }

  else if (mode == MINUTES) {

    alarmMinute = (alarmMinute + 1) % 60;
  }
}

// =====================================
// DOUBLE APPUI
// =====================================

void doubleAppui() {

  if (mode == HORLOGE) {

    arreterAlarme();
    mode = HEURES;
  }

  else if (mode == HEURES) {

    mode = MINUTES;
  }

  else {

    mode = HEURES;
  }
}

// =====================================
// SAUVEGARDE EEPROM
// =====================================

void sauvegarderAlarme() {

  EEPROM.update(0, alarmHour);
  EEPROM.update(1, alarmMinute);
  EEPROM.update(2, 0xA5);

  Serial.println(F("ALARME SAUVEGARDEE"));
}

// =====================================
// GESTION DE L'ALARME
// =====================================

void gererAlarme(RtcDateTime now) {

  uint32_t minuteActuelle =
    now.TotalSeconds() / 60UL;

  bool correspondance =
    now.Hour() == alarmHour &&
    now.Minute() == alarmMinute;

  // Bouton STOP
  if (digitalRead(STOP) == LOW) {

    if (correspondance) {
      derniereAlarme = minuteActuelle;
    }

    arreterAlarme();
    return;
  }

  // Pas de sonnerie pendant le reglage
  if (mode != HORLOGE) {

    arreterAlarme();
    return;
  }

  // Declenchement
  if (correspondance &&
      minuteActuelle != derniereAlarme) {

    sonnerie = true;

    debutSonnerie = millis();

    derniereAlarme = minuteActuelle;

    Serial.println(F("ALARME DECLENCHEE"));
  }

  // Sonnerie intermittente
  if (sonnerie) {

    unsigned long duree =
      millis() - debutSonnerie;

    if (duree >= 60000UL) {

      arreterAlarme();
    }

    else if ((duree / 500) % 2 == 0) {

      digitalWrite(BUZZER, BUZZER_ON);
    }

    else {

      digitalWrite(BUZZER, BUZZER_OFF);
    }
  }

  else {

    digitalWrite(BUZZER, BUZZER_OFF);
  }
}

// =====================================
// ARRET DE L'ALARME
// =====================================

void arreterAlarme() {

  sonnerie = false;

  digitalWrite(BUZZER, BUZZER_OFF);
}

// =====================================
// AFFICHAGE DES NOMBRES
// =====================================

void afficherDeuxChiffres(uint8_t valeur) {

  if (valeur < 10) {
    display.print('0');
  }

  display.print(valeur);
}

// =====================================
// AFFICHAGE OLED
// =====================================

void afficherEcran(RtcDateTime now) {

  display.clearDisplay();

  if (mode == HORLOGE) {

    // Date
    display.setTextSize(1);
    display.setCursor(0, 0);

    afficherDeuxChiffres(now.Day());
    display.print('/');
    afficherDeuxChiffres(now.Month());
    display.print('/');
    display.print(now.Year());

    // Heure actuelle
    display.setTextSize(2);
    display.setCursor(16, 20);

    afficherDeuxChiffres(now.Hour());
    display.print(':');
    afficherDeuxChiffres(now.Minute());
    display.print(':');
    afficherDeuxChiffres(now.Second());

    // Separateur
    display.drawLine(
      0, 43, 127, 43, SSD1306_WHITE
    );

    // Heure de l'alarme
    display.setTextSize(1);
    display.setCursor(0, 53);

    display.print(F("ALARM "));

    afficherDeuxChiffres(alarmHour);
    display.print(':');
    afficherDeuxChiffres(alarmMinute);

    // Etat de l'alarme
    display.setCursor(104, 53);

    if (sonnerie) {
      display.print(F("RING"));
    }

    else {
      display.print(F("ON"));
    }
  }

  else {

    // Menu de reglage
    display.setTextSize(1);
    display.setCursor(19, 0);
    display.print(F("REGLAGE ALARME"));

    display.setTextSize(3);
    display.setCursor(19, 19);

    afficherDeuxChiffres(alarmHour);
    display.print(':');
    afficherDeuxChiffres(alarmMinute);

    // Selection des heures
    if (mode == HEURES) {

      display.fillRect(
        19, 45, 36, 3, SSD1306_WHITE
      );
    }

    // Selection des minutes
    else if (mode == MINUTES) {

      display.fillRect(
        73, 45, 36, 3, SSD1306_WHITE
      );
    }

    display.setTextSize(1);
    display.setCursor(22, 55);
    display.print(F("LONG = OK"));
  }

  display.display();
}