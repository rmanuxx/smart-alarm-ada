#include <Wire.h>

void setup() {
  Wire.begin();
  Serial.begin(9600);
}

void loop() {
  Serial.println("Recherche des appareils I2C...");

  int compteur = 0;

  for (byte adresse = 1; adresse < 127; adresse++) {

    Wire.beginTransmission(adresse);

    byte erreur = Wire.endTransmission();

    if (erreur == 0) {
      Serial.print("Appareil detecte : 0x");
      Serial.println(adresse, HEX);
      compteur++;
    }
  }

  if (compteur == 0) {
    Serial.println("Aucun appareil detecte");
  }

  delay(3000);
}
