# Loop activity indicator

## Objective and provenance
Loop activity indicator. Reconstructed standalone wrapper around the historical LED statements.

## Components and wiring
Uno built-in LED. Follow the relevant rows in [wiring](../../docs/wiring.md); disconnect power before changing connections.

## Libraries
None.

## Code explanation
LED L changes state every 500 ms. See the sketch in this folder. Blocking delays in these historical component tests are preserved.

## Procedure and expected behavior
Open the matching .ino in Arduino IDE, select Arduino Uno and your port, compile, then upload. LED L changes state every 500 ms. For buttons test each input alone and together; for the RTC observe successive seconds. This test replaces the installed alarm firmware.

## Actual observed behavior
No physical result supplied for the diagnostic LED test.

## Problems, adjustments and corrections
Reconstructed from historical setup/loop snippets; no standalone original was supplied. LED activity is not proof of RTC accuracy.

## Final status
Historical evidence is described above. No hardware test was performed while organizing this repository. Compilation results are in [verification](../../docs/verification.md).
