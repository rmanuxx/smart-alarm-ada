# Buzzer polarity

## Objective and provenance
Buzzer polarity. Original code extracted from the supplied conversation; not an original on-disk historical file.

## Components and wiring
Three-pin active buzzer module and Uno. Follow the relevant rows in [wiring](../../docs/wiring.md); disconnect power before changing connections.

## Libraries
None.

## Code explanation
HIGH sounds for three seconds, LOW is silent for three seconds. See the sketch in this folder. Blocking delays in these historical component tests are preserved.

## Procedure and expected behavior
Open the matching .ino in Arduino IDE, select Arduino Uno and your port, compile, then upload. HIGH sounds for three seconds, LOW is silent for three seconds. For buttons test each input alone and together; for the RTC observe successive seconds. This test replaces the installed alarm firmware.

## Actual observed behavior
User explicitly confirmed sound during the first HIGH interval.

## Problems, adjustments and corrections
Earlier active LOW assumption was corrected. The three-second interval belongs to this test, not the final alarm duration.

## Final status
Historical evidence is described above. No hardware test was performed while organizing this repository. Compilation results are in [verification](../../docs/verification.md).
