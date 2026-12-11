// Reconstructed standalone test from the historical diagnostic snippets.
void setup() { pinMode(LED_BUILTIN, OUTPUT); }
void loop() { digitalWrite(LED_BUILTIN, (millis() / 500) % 2); }
