#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define STOP 2
#define RESET 3

Adafruit_SSD1306 display(128, 64, &Wire, -1);

void setup() {
  pinMode(STOP, INPUT_PULLUP);
  pinMode(RESET, INPUT_PULLUP);

  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(2);
}

void loop() {
  display.clearDisplay();
  display.setCursor(0, 24);

  if (digitalRead(STOP) == LOW &&
      digitalRead(RESET) == LOW) {
    display.print("STOP+RESET");
  }
  else if (digitalRead(STOP) == LOW) {
    display.print("STOP");
  }
  else if (digitalRead(RESET) == LOW) {
    display.print("RESET");
  }
  else {
    display.print("ATTENTE");
  }

  display.display();
}
