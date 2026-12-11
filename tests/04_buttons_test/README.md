# Button input and OLED

## Objective and provenance
Button input and OLED. Original code extracted from the supplied conversation; not an original on-disk historical file.

## Components and wiring
Two buttons, OLED and Uno. Follow the relevant rows in [wiring](../../docs/wiring.md); disconnect power before changing connections.

## Libraries
Adafruit SSD1306, Adafruit GFX Library, Adafruit BusIO, Wire.

## Code explanation
ATTENTE, STOP, RESET or STOP+RESET follows the inputs. See the sketch in this folder. Blocking delays in these historical component tests are preserved.

## Procedure and expected behavior
Open the matching .ino in Arduino IDE, select Arduino Uno and your port, compile, then upload. ATTENTE, STOP, RESET or STOP+RESET follows the inputs. For buttons test each input alone and together; for the RTC observe successive seconds. This test replaces the installed alarm firmware.

## Actual observed behavior
User reported: button display OK.

## Problems, adjustments and corrections
INPUT_PULLUP makes a pressed button LOW. This historical test has no debounce or gesture detection; STOP+RESET may clip at text size 2.

## Final status
Historical evidence is described above. No hardware test was performed while organizing this repository. Compilation results are in [verification](../../docs/verification.md).
