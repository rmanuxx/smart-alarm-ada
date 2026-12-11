# OLED, RTC and buttons integration

## Objective and provenance
OLED, RTC and buttons integration. Original code extracted from the supplied conversation; not an original on-disk historical file.

## Components and wiring
OLED, DS1302, two buttons and Uno. Follow the relevant rows in [wiring](../../docs/wiring.md); disconnect power before changing connections.

## Libraries
Adafruit SSD1306, Adafruit GFX Library, Adafruit BusIO, Wire, Rtc by Makuna.

## Code explanation
Date/time and button status appear; seconds advance. See the sketch in this folder. Blocking delays in these historical component tests are preserved.

## Procedure and expected behavior
Open the matching .ino in Arduino IDE, select Arduino Uno and your port, compile, then upload. Date/time and button status appear; seconds advance. For buttons test each input alone and together; for the RTC observe successive seconds. This test replaces the installed alarm firmware.

## Actual observed behavior
No complete checklist pass for this exact sketch. Later user reported general operation, then power-bank freezing.

## Problems, adjustments and corrections
Historical intermediate integration excludes buzzer, EEPROM and gesture UI. Use the main sketch for full integration acceptance.

## Final status
Historical evidence is described above. No hardware test was performed while organizing this repository. Compilation results are in [verification](../../docs/verification.md).
