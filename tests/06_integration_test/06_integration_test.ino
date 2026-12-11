#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <ThreeWire.h>
#include <RtcDS1302.h>

#define STOP 2
#define RESET 3

Adafruit_SSD1306 display(128, 64, &Wire, -1);

ThreeWire myWire(6, 5, 7);
RtcDS1302<ThreeWire> Rtc(myWire);

void setup() {
  pinMode(STOP, INPUT_PULLUP);
  pinMode(RESET, INPUT_PULLUP);

  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.setTextColor(SSD1306_WHITE);

  Rtc.Begin();
  Rtc.SetIsWriteProtected(false);
  Rtc.SetIsRunning(true);

  if (!Rtc.IsDateTimeValid()) {
    Rtc.SetDateTime(RtcDateTime(__DATE__, __TIME__));
  }
}

void loop() {
  RtcDateTime now = Rtc.GetDateTime();

  display.clearDisplay();

  if (!now.IsValid() || now.Hour() > 23 ||
      now.Minute() > 59 || now.Second() > 59) {
    display.setTextSize(1);
    display.setCursor(0, 20);
    display.print("ERREUR RTC");
    display.display();
    delay(100);
    return;
  }

  char heure[9];
  char date[11];

  snprintf(heure, sizeof(heure), "%02u:%02u:%02u",
           now.Hour(), now.Minute(), now.Second());

  snprintf(date, sizeof(date), "%02u/%02u/%04u",
           now.Day(), now.Month(), now.Year());

  // Affichage de la date
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print(date);

  // Affichage de l'heure
  display.setTextSize(2);
  display.setCursor(16, 20);
  display.print(heure);

  display.drawLine(0, 43, 127, 43, SSD1306_WHITE);

  // Verification des boutons
  display.setTextSize(1);
  display.setCursor(0, 53);

  if (digitalRead(STOP) == LOW) {
    display.print("STOP");
  }
  else if (digitalRead(RESET) == LOW) {
    display.print("RESET");
  }
  else {
    display.print("SYSTEME OK");
  }

  display.display();
  delay(50);
}
