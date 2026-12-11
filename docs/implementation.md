# Implementation and acceptance

The source is the latest complete user-supplied implementation, preserved without edits, including French comments and on-device text. It is not labelled a verified stable release.

`gererBouton` debounces RESET for 30 ms and handles a 350 ms single-click waiting window and a 1500 ms long press. Double press enters HEURES from HORLOGE, then alternates HEURES/MINUTES. Single press increments the selected value. Long press saves and exits editing. STOP is checked as a level without debounce; it silences sound and marks a matching minute as handled. There is no inactivity exit timer.

`gererAlarme` matches hour/minute and stores the absolute handled minute in RAM. Editing suppresses ringing. Ringing alternates 500 ms HIGH/LOW and ends after 60 seconds. `sauvegarderAlarme` updates EEPROM bytes 0/1 and marker 0xA5 at byte 2. This write sequence is not transactional. Restarting during a matching minute can retrigger because the handled minute is not persisted.

RTC starts running and is set to compilation time if invalid or older than compilation. It does not correct a clock ahead of compilation. `afficherEcran` draws date, time, alarm and status every 150 ms when recovery is inactive. `afficherDeuxChiffres` supplies leading zeros.

`verifierOLED` responds to Wire timeout flags, suspends drawing and retries no more often than once a second, probing 0x3C before reinitializing. Timeout is 25000 microseconds per Wire operation, not a bound for the entire loop. Initial allocation failure deliberately stops forever with LED HIGH. OLED absence with NACK alone may not set the timeout flag. Recovery happens before STOP handling and can delay button response. No watchdog or guaranteed recovery from a physically stuck bus is implemented. LED is a loop heartbeat, not synchronized with the alarm.

## Hardware acceptance checklist (pending)
Record board/library versions, power source, elapsed duration and actual results. Verify startup silence; valid date and advancing seconds; single/double/long RESET gestures; 23-to-0 and 59-to-0 wrapping; EEPROM persistence; alarm set one minute ahead; STOP silence and no restart in the same minute; automatic 60-second cutoff; edit-mode suppression; RTC battery retention. Observe at least 24 hours on USB and the intended power bank. Record LED and Serial recovery behavior during any freeze. Do not disconnect live wiring to force faults.

Potential improvements, not applied: diagnose NACK-only loss, bound recovery latency, measure SRAM headroom, validate power stability, make EEPROM writes resilient to interruption and design a verified hardware bus recovery strategy.
