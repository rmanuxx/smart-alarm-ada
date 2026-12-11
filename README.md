# Arduino Smart Alarm

A breadboard alarm clock developed incrementally on Arduino Uno with a DS1302, I2C OLED and active buzzer. This repository records the actual component tests, UI development and debugging journey.

**Status:** latest supplied implementation preserved; sustained stability after OLED recovery changes is not yet confirmed. No new hardware validation is claimed.

## Objectives and features
Display date and time, configure a daily alarm with two buttons, retain alarm settings in EEPROM and retain RTC time with a backup battery. The latest sketch adds a loop heartbeat and I2C timeout recovery. Sound alternates every 500 ms with a 60-second cutoff.

## Hardware and software
See [bill of materials](docs/components.md) and [complete wiring](docs/wiring.md). Target: Arduino Uno, OLED 128 x 64 at 0x3C, DS1302 and three-pin active HIGH buzzer.

Install Arduino IDE with Arduino AVR Boards and libraries Adafruit SSD1306, Adafruit GFX Library, Adafruit BusIO and Rtc by Makuna. Wire and EEPROM come with the board core. Required Wire APIs include setWireTimeout/getWireTimeoutFlag/clearWireTimeoutFlag; SSD1306 must support the four-argument begin call. See [verification](docs/verification.md) for actual local versions and build results.

| Connection | Uno |
|---|---|
| OLED SDA / SCL / VDD / GND | A4 / A5 / 3.3 V / GND |
| RTC CLK / DAT / RST / VCC / GND | D5 / D6 / D7 / 5 V / GND |
| STOP / RESET buttons | D2 / D3, each to GND |
| Buzzer S / VCC / GND | D8 / 5 V / GND |
| Heartbeat | LED_BUILTIN |

## Architecture
```mermaid
flowchart LR
  RTC[DS1302] -->|ThreeWire| UNO[Arduino Uno]
  Buttons[STOP and RESET] --> UNO
  UNO -->|I2C| OLED[SSD1306]
  UNO --> Buzzer[Active HIGH buzzer]
  UNO <--> EEPROM[Alarm settings]
  UNO --> LED[Loop heartbeat]
```

```mermaid
stateDiagram-v2
  [*] --> Clock
  Clock --> Hours: double RESET
  Hours --> Minutes: double RESET
  Minutes --> Hours: double RESET
  Hours --> Clock: long RESET / save
  Minutes --> Clock: long RESET / save
  Clock --> Ringing: matching unhandled minute
  Ringing --> Clock: STOP or 60 seconds
  Ringing --> Hours: double RESET / silence
```

Single RESET increments the selected field. Long RESET means 1.5 seconds. STOP silences the alarm. RESET is a UI button, not the board's physical reset. Full function/state details and acceptance procedure: [implementation](docs/implementation.md).

## Installation and use
1. With power disconnected, assemble the verified pin mapping and check module voltage compatibility.
2. Install dependencies and select Arduino Uno and the actual serial port.
3. Open src/smart_alarm/smart_alarm.ino; compile and upload. Ensure the computer date/time is correct before compilation.
4. Double-press RESET to edit hours, single-press to increment, double-press to switch minutes, then hold RESET to save and return.
5. Set an alarm one minute ahead and follow the [acceptance checklist](docs/implementation.md). Serial Monitor at 9600 baud is optional for logs.

## Component tests
- [I2C scanner](tests/00_i2c_scanner)
- [OLED greeting](tests/01_oled_test)
- [DS1302 clock](tests/02_rtc_test)
- [Buzzer polarity](tests/03_buzzer_test)
- [Buttons and OLED](tests/04_buttons_test)
- [Diagnostic LED](tests/05_led_test)
- [Intermediate integration](tests/06_integration_test)

Each sketch replaces the firmware on upload. Historical tests retain their original behavior; the RTC test overwrites time on every restart. LED standalone test is reconstructed. Full system integration uses the main sketch.

## Development and technical challenges
The [retrospective log](docs/development-log.md) tracks component identification, independent tests, UI/EEPROM integration and debugging. [Troubleshooting](docs/troubleshooting.md) distinguishes confirmed loose-ground corrections and HIGH buzzer polarity from unverified synchronization and freeze recovery outcomes. [Changelog](CHANGELOG.md) records repository milestones without invented releases.

## Repository structure
```text
arduino-smart-alarm/
  tests/00_i2c_scanner/ ... 06_integration_test/  (matching .ino + README each)
  src/smart_alarm/smart_alarm.ino
  docs/  wiring, components, troubleshooting, development-log,
         implementation, verification, license-status, repository-report
  media/photos/.gitkeep
  media/videos/.gitkeep
  README.md
  CHANGELOG.md
  LICENSE
  .gitignore
```
Licensed under the MIT License. See [file inventory and commit plan](docs/repository-report.md).

## Demonstration
Photos and videos have not been supplied as files. The media folders are placeholders; no simulated images or fabricated demonstrations are included.

## Known limitations and future improvements
Power-bank freezing has not been conclusively resolved by hardware evidence. Supply integrity and exact OLED electrical compatibility need checking. Recovery handles timeout flags, not every OLED failure. Alarm suppression is not persisted across reset; there is no snooze, alarm-disable UI, watchdog or automatic edit timeout. Potential improvements are listed separately in [implementation](docs/implementation.md) and have not been applied to the supplied source.

## License
[MIT License](LICENSE), selected by the owner. See [license details](docs/license-status.md). Third-party dependency licenses remain applicable.
