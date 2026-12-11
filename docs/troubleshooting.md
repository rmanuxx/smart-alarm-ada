# Troubleshooting

## Missing GFX header

Problem and symptoms: Compilation reported Adafruit_GFX.h missing.

Possible causes: Library absent.

Diagnostic procedure: Inspect Library Manager and compile OLED test.

Attempted solutions: Installed GFX and dependencies.

Confirmed solution/evidence: User subsequently reported OLED working.

Final status: Resolved historically.

Lesson: Install actual dependencies before debugging wiring.

## OLED blackout / ground contacts

Problem and symptoms: Display stopped and user reported loose or incorrect GND.

Possible causes: Intermittent common ground.

Diagnostic procedure: Power off, inspect continuity and secure connections.

Attempted solutions: Ground connection corrected, twice in the conversation.

Confirmed solution/evidence: User identified the GND faults.

Final status: Those faults confirmed; later freezing is separate.

Lesson: Software changes cannot repair loose contacts.

## Seven-minute RTC offset

Problem and symptoms: User reported seven minutes slow.

Possible causes: Valid stale RTC time bypassed validity-only synchronization.

Diagnostic procedure: Compare date/time with the build computer and inspect initialization.

Attempted solutions: Set compilation time when invalid or earlier than build time.

Confirmed solution/evidence: No measured corrected offset supplied.

Final status: Adjustment implemented; precision unverified.

Lesson: Compilation time includes build/upload delay and is not network synchronization.

## Buzzer polarity and blackout

Problem and symptoms: Buzzer sounded while OLED remained dark.

Possible causes: Wrong assumed polarity, supply load or contact problems.

Diagnostic procedure: Isolate buzzer and run HIGH/LOW test.

Attempted solutions: Switched to three-pin module; corrected HIGH/LOW constants.

Confirmed solution/evidence: User confirmed HIGH produces sound.

Final status: Polarity resolved; blackout electrical cause not conclusively isolated.

Lesson: Three seconds describes polarity test intervals, not final alarm duration.

## Power-bank freeze

Problem and symptoms: Time stopped updating; restart restored current time.

Possible causes: I2C blocking, unstable supply, contacts or other program stall; serial-port explanation unconfirmed.

Diagnostic procedure: Observe LED L during freeze, compare stable USB supply, inspect wiring and recovery logs.

Attempted solutions: Heartbeat, 25 ms Wire timeout, OLED reinitialization with one-second retry pacing.

Confirmed solution/evidence: No sustained hardware result after latest patch.

Final status: Open.

Lesson: RTC continuing to count is suggested, not proven, by current time after reset.
