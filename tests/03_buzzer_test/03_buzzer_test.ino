#define BUZZER 8

void setup() {
  digitalWrite(BUZZER, HIGH);
  pinMode(BUZZER, OUTPUT);
}

void loop() {
  digitalWrite(BUZZER, HIGH);
  delay(3000);

  digitalWrite(BUZZER, LOW);
  delay(3000);
}
