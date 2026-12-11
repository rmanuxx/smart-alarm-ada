#include <ThreeWire.h>
#include <RtcDS1302.h>

// DAT, CLK, RST
ThreeWire myWire(6, 5, 7);
RtcDS1302<ThreeWire> Rtc(myWire);

void setup() {
  Serial.begin(9600);
  Rtc.Begin();

  Rtc.SetIsWriteProtected(false);
  Rtc.SetIsRunning(true);

  // Regler l'horloge selon la date
  // et l'heure de compilation
  Rtc.SetDateTime(
    RtcDateTime(__DATE__, __TIME__)
  );
}

void loop() {
  RtcDateTime now = Rtc.GetDateTime();

  Serial.print(now.Hour());
  Serial.print(":");
  Serial.print(now.Minute());
  Serial.print(":");
  Serial.println(now.Second());

  delay(1000);
}
