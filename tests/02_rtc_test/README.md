# RTC serial clock

## Objective and provenance
RTC serial clock. Original code extracted from the supplied conversation; not an original on-disk historical file.

## Components and wiring
DS1302 and Uno. Follow the relevant rows in [wiring](../../docs/wiring.md); disconnect power before changing connections.

## Libraries
Rtc by Makuna (includes ThreeWire).

## Code explanation
Time advances in the Serial Monitor at 9600 baud. See the sketch in this folder. Blocking delays in these historical component tests are preserved.

## Procedure and expected behavior
Open the matching .ino in Arduino IDE, select Arduino Uno and your port, compile, then upload. Time advances in the Serial Monitor at 9600 baud. For buttons test each input alone and together; for the RTC observe successive seconds. This test replaces the installed alarm firmware.

## Actual observed behavior
No isolated pass report for this exact sketch; later integrated operation was reported.

## Problems, adjustments and corrections
This historical test sets compilation time on EVERY restart. Upload the main sketch after testing.

## Final status
Historical evidence is described above. No hardware test was performed while organizing this repository. Compilation results are in [verification](../../docs/verification.md).
